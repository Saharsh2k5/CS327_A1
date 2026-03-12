#include <stdio.h>
#include <string.h>
int isEnd(char c){
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r'){
        return 1;
    }
    return 0;
}
int isLetter(char c){
    if(('a'<=c && c<='z') || ('A'<=c && c<='Z')){
        return 1;
    }
    return 0;
}

int isDigit(char c){
    if('0'<=c && c<='9'){
        return 1;
    }
    return 0;
}

int compare(char *s,char *t){
    if(strlen(s)!=strlen(t)){
        return 0;
    }
    while(*s!='\0'){
        if(*s != *t){
            return 0;
        }
        s++;
        t++;
    }
    return 1;
}
void print_token(char token[]){
    char KEYWORDS[][7]={"int","float","char","if","else","while","return"};


    char *ch=token;
    
    for(int i=0;i<7;i++){
        if(compare(KEYWORDS[i],ch)){
            printf("<KEYWORD, %s>\n",ch);
            return;
        }
    }

    int hasdigit=0,hasletter=0,_has=0;
    char *run=ch;
    while((*run)!='\0'){
        if(isDigit(*run)){
            if(!hasdigit) hasdigit=1;
        }else if(isLetter(*run)){
            if(!hasletter) hasletter=1;
        }else if(*run=='_'){
            if(!_has) _has=1;
        }else{
            printf("<UNKNOWN, %s>\n",ch);
            return;
        }
        run++;
    }
    if(hasdigit){
        if(!hasletter && !_has){
            printf("<NUMBER, %s>\n",ch);
            return;
        }else if(isLetter(ch[0]) || ch[0]=='_'){
            printf("<IDENTIFIER, %s>\n",ch);
            return;
        }else{
            printf("<UNKNOWN, %s>\n",ch);
            return;
        }
    }
    printf("<IDENTIFIER, %s>\n",ch);
    return;
}

int main(){
    char line[1000000];
    while(fgets(line, sizeof(line),stdin)!=NULL){
        char *c=line;
        char token[1000000]="";int ind=0;
        while(*c!='\0' && ind<1000000){
            if(isEnd(*c)){
                token[ind]='\0';
                if(ind>0) print_token(token);
                ind=0;
                token[0]='\0';
            }else if(*c == '{' || *c=='}' || *c=='(' || *c==')' || *c==';'  || *c==','){
                token[ind]='\0';
                if(ind>0) print_token(token);
                printf("<PUNCTUATION, %c>\n",*c);
                ind=0;
                token[0]='\0';
            }
            else if(*c == '+' || *c=='-' || *c=='*' || *c=='/' || *c=='='){
                    token[ind]='\0';
                    if(ind>0) print_token(token);
                    printf("<OPERATOR, %c>\n",*c);
                    ind=0;
                    token[0]='\0';
            }
            else{
                if(isLetter(*c) || isDigit(*c) || *c=='_'){
                    token[ind++]=*c;
                }else{
                    token[ind]='\0';
                    if(ind>0) print_token(token);
                    printf("<UNKNOWN, %c>\n",*c);
                    ind=0;
                    token[0]='\0';
                }
            }
            c++;
        }
        token[ind]='\0';
        if(ind>0) print_token(token);
    }
    return 0;
}