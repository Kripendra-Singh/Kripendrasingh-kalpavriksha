#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int size=50;
int max=100;

int issdigit(char n){
if(n>='0'&&n<='9'){
return 1;
}
return 0;
}
char *decode(char *str,char **strstack,int *strtop,int *stack,int *top){

char *currstr=malloc(max*sizeof(char *));
if(currstr==NULL) return NULL;
int number=0;
for(int i=0;str[i]!='\0';i++){
if(issdigit(str[i])) number=number*10+(str[i]-'0');

else if(str[i]=='['){
stack[++(*top)]=number;
number=0;
strcpy(strstack[++(*strtop)],currstr);
strcpy(currstr,"");
}
else if(str[i]>='a'&&str[i]<='z'){
int len=strlen(currstr);
currstr[len]=str[i];
currstr[len+1]='\0';

}

else if(str[i]==']'){
int repeat=stack[(*top)--];
char *prev=malloc(size*sizeof(char));
if(prev==NULL) return NULL;
strcpy(prev, strstack[(*strtop)--]);
char *temp=malloc(size*sizeof(char));
if(temp==NULL) return NULL;
strcpy(temp,"");
for(int i=0;i<repeat;i++){
strcat(temp,currstr);
}
strcpy(currstr,prev);

strcat(currstr,temp);
}
}
return currstr;
}

 int main(){


char **strstack=malloc(size*sizeof(char *));
if(strstack==NULL) return 0;
for(int i=0;i<size;i++){
strstack[i]=malloc(max*sizeof(char));
if(strstack[i]==NULL){
free(strstack[i]);
return 0;
}
}
int *stack=malloc(size*sizeof(int));
if(stack==NULL) return 0;   
int top=-1;

int strtop=-1;

char *str=malloc(max*sizeof(char));
printf("enter string \n");
scanf("%99s",str);
char *res=decode(str,strstack,&strtop,stack,&top);
int i=0;
while(res[i]!='\0'){
printf("%c",res[i]);
i++;
}
return 0;
}



