#include<stdio.h>
#include<stdlib.h>

int *nsl(int *stack,int *top,int *arr,int n){
int *res=malloc(n*sizeof(int));
if(res==NULL) return NULL;

for(int i=0;i<n;i++){
while(*top!=-1&&arr[i]<=arr[stack[*top]]){
(*top)--;
}
if(*top==-1) res[i]=-1;
else res[i]=stack[*top];
stack[++(*top)]=i;
}
 return res;
}

 int *nsr(int *stack,int *top,int *arr,int n){
int *res=malloc(n*sizeof(int));
if(res==NULL) return NULL;

for(int i=n-1;i>=0;i--){
while(*top!=-1&&arr[i]<=arr[stack[*top]]){
(*top)--;
}
if(*top==-1) res[i]=n;
else res[i]=stack[*top];
stack[++(*top)]=i;
}
 return res;
}

void display(int *arr,int n){
for(int i=0;i<n;i++){
printf("%d ",arr[i]);
}
printf("\n");
}

int main(){
int n;

int top=-1;
printf("enter no. of elements\n");
scanf("%d",&n);

int *arr=malloc(n*sizeof(int));
if(arr==NULL) return 0;

printf("enter elements of array \n");
for(int i=0;i<n;i++){
scanf("%d",arr+i);
}
int *stack=malloc(n*sizeof(int));
if(stack==NULL) return 0;



int *NSL=nsl(stack,&top,arr,n);
top=-1;
int *NSR=nsr(stack,&top,arr,n);
int max=-1;

long long maxArea = 0;
int bestLeft = 0;
int bestRight = 0;
int bestHeight = 0;

for(int i = 0; i < n; i++)
{
    int left = NSL[i] + 1;
    int right = NSR[i] - 1;

    int width = right - left + 1;

    long long area = (long long)arr[i] * width;

    if(area > maxArea)
    {
        maxArea = area;
        bestLeft = left;
        bestRight = right;
        bestHeight = arr[i];
    }
    else if(area == maxArea && area > 0)
    {
        if(left < bestLeft ||
          (left == bestLeft && right < bestRight))
        {
            bestLeft = left;
            bestRight = right;
            bestHeight = arr[i];
        }
    }
}

printf("%lld %d %d %d\n",
       maxArea, bestLeft, bestRight, bestHeight);


return 0;
}
