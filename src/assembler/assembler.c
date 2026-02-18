#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "assembler.h"
#include "opcode.h"

typedef struct {
    char name[64];
    int32_t addr;
} Label;

typedef struct {
    Label *items;
    int32_t n, cap;
} LabelTable;

static void lt_init(LabelTable *t){ t->items=NULL; t->n=0; t->cap=0; }
static void lt_free(LabelTable *t){ free(t->items); t->items=NULL; t->n=t->cap=0; }

static int lt_put(LabelTable *t, const char *name, int32_t addr){
    for(int i=0;i<t->n;i++){
        if(strcmp(t->items[i].name,name)==0) return 0; // duplicate
    }
    if(t->n==t->cap){
        t->cap = t->cap? t->cap*2 : 32;
        t->items = (Label*)realloc(t->items, sizeof(Label)*t->cap);
        if(!t->items) return 0;
    }
    strncpy(t->items[t->n].name, name, 63);
    t->items[t->n].name[63]='\0';
    t->items[t->n].addr = addr;
    t->n++;
    return 1;
}

static int lt_get(const LabelTable *t, const char *name, int32_t *out){
    for(int i=0;i<t->n;i++){
        if(strcmp(t->items[i].name,name)==0){ *out=t->items[i].addr; return 1; }
    }
    return 0;
}

static char* strip_comment(char *line){
    for(char *p=line; *p; p++){
        if(*p=='#' || *p==';'){ *p='\0'; break; }
    }
    return line;
}

static void trim(char *s){
    // left
    char *p=s;
    while(isspace((unsigned char)*p)) p++;
    if(p!=s) memmove(s,p,strlen(p)+1);
    // right
    int n=(int)strlen(s);
    while(n>0 && isspace((unsigned char)s[n-1])) s[--n]='\0';
}

static int is_label_def(const char *s){
    int n=(int)strlen(s);
    return n>0 && s[n-1]==':';
}

static int op_from_mnemonic(const char *m){
    if(!strcmp(m,"NOP")) return OP_NOP;
    if(!strcmp(m,"PUSH")) return OP_PUSH;
    if(!strcmp(m,"ADD")) return OP_ADD;
    if(!strcmp(m,"SUB")) return OP_SUB;
    if(!strcmp(m,"MUL")) return OP_MUL;
    if(!strcmp(m,"DIV")) return OP_DIV;
    if(!strcmp(m,"DUP")) return OP_DUP;
    if(!strcmp(m,"DROP")) return OP_DROP;
    if(!strcmp(m,"LOAD")) return OP_LOAD;
    if(!strcmp(m,"STORE")) return OP_STORE;
    if(!strcmp(m,"JMP")) return OP_JMP;
    if(!strcmp(m,"JZ")) return OP_JZ;
    if(!strcmp(m,"CALL")) return OP_CALL;
    if(!strcmp(m,"RET")) return OP_RET;
    if(!strcmp(m,"PRINT")) return OP_PRINT;
    if(!strcmp(m,"HALT")) return OP_HALT;
    return -1;
}

static int imm_count_for_op(int op){
    switch(op){
        case OP_PUSH:  return 1;
        case OP_LOAD:  return 1;
        case OP_STORE: return 1;
        case OP_JMP:   return 1;
        case OP_JZ:    return 1;
        case OP_CALL:  return 2; // addr, nlocals
        default:       return 0;
    }
}

static int parse_i32(const char *s, int32_t *out){
    char *end=NULL;
    long v = strtol(s,&end,10);
    if(end==s || *end!='\0') return 0;
    if(v < INT32_MIN || v > INT32_MAX) return 0;
    *out=(int32_t)v;
    return 1;
}

static void vec_push(int32_t **buf, int32_t *len, int32_t *cap, int32_t v){
    if(*len==*cap){
        *cap = *cap? (*cap*2) : 256;
        *buf = (int32_t*)realloc(*buf, sizeof(int32_t)*(*cap));
        if(!*buf){ fprintf(stderr,"asm: OOM\n"); exit(1); }
    }
    (*buf)[(*len)++] = v;
}

int assemble_file(const char *asm_path, AsmProgram *out){
    memset(out,0,sizeof(*out));
    FILE *f = fopen(asm_path,"r");
    if(!f){ fprintf(stderr,"asm: cannot open %s\n", asm_path); return 0; }

    LabelTable labels; lt_init(&labels);

    // Pass 1: find label addresses (address is index in int32 code array)
    char line[512];
    int32_t addr=0;
    while(fgets(line,sizeof(line),f)){
        strip_comment(line);
        trim(line);
        if(line[0]=='\0') continue;

        if(is_label_def(line)){
            line[strlen(line)-1]='\0';
            trim(line);
            if(line[0]=='\0' || !lt_put(&labels,line,addr)){
                fprintf(stderr,"asm: duplicate/invalid label\n");
                lt_free(&labels); fclose(f); return 0;
            }
            continue;
        }

        // instruction
        char *mn = strtok(line," \t\r\n");
        if(!mn) continue;
        for(char *p=mn; *p; p++) *p = (char)toupper((unsigned char)*p);

        int op = op_from_mnemonic(mn);
        if(op<0){ fprintf(stderr,"asm: unknown mnemonic %s\n", mn); lt_free(&labels); fclose(f); return 0; }
        addr += 1 + imm_count_for_op(op);
    }

    // Pass 2: emit code, resolve labels
    rewind(f);
    int32_t *code=NULL; int32_t clen=0, ccap=0;

    while(fgets(line,sizeof(line),f)){
        strip_comment(line);
        trim(line);
        if(line[0]=='\0') continue;

        if(is_label_def(line)) continue;

        char tmp[512];
        strncpy(tmp,line,sizeof(tmp)-1);
        tmp[sizeof(tmp)-1]='\0';

        char *mn = strtok(tmp," \t\r\n");
        if(!mn) continue;
        for(char *p=mn; *p; p++) *p = (char)toupper((unsigned char)*p);

        int op = op_from_mnemonic(mn);
        if(op<0){ fprintf(stderr,"asm: unknown mnemonic %s\n", mn); free(code); lt_free(&labels); fclose(f); return 0; }

        vec_push(&code,&clen,&ccap,(int32_t)op);

        int ic = imm_count_for_op(op);
        for(int i=0;i<ic;i++){
            char *tok = strtok(NULL," \t\r\n");
            if(!tok){ fprintf(stderr,"asm: missing operand\n"); free(code); lt_free(&labels); fclose(f); return 0; }

            int32_t v=0;
            if(parse_i32(tok,&v)){
                vec_push(&code,&clen,&ccap,v);
            } else {
                // label
                int32_t a=0;
                if(!lt_get(&labels,tok,&a)){
                    fprintf(stderr,"asm: unknown label %s\n", tok);
                    free(code); lt_free(&labels); fclose(f); return 0;
                }
                vec_push(&code,&clen,&ccap,a);
            }
        }
    }

    fclose(f);
    lt_free(&labels);

    out->code = code;
    out->len = clen;
    return 1;
}

void asm_free(AsmProgram *p){
    if(p && p->code){
        free(p->code);
        p->code=NULL;
        p->len=0;
    }
}
