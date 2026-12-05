#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 7
typedef struct heap{

int data;



}heap;


void swap (heap *a,heap *b){
int temp;
//a->data =  (*a).data
temp = a->data;
(*a).data = b->data;
(*b).data = temp;


}



void heapify(heap *hp,int i,int n){
int eb = i;
int sol = 2*eb+1;
int sag = 2*eb+2;
if(sol<=n && hp[eb].data<hp[sol].data){//hp[i] = hp[eb] burada
eb = sol;
}
if(sag<=n && hp[eb].data<hp[sag].data){
eb = sag;
}
if(eb != i)
{

swap(&(hp[i]),&(hp[eb]));
heapify(hp,eb,n);

}

return;






}





void max_heap(heap *hp,int n){

for(int i = (n-1)/2;i>=0;i--){
heapify(hp,i,n);

}



}









int main(){
int *dizi;
int n;
srand(time(NULL));
heap *hp;
hp = (heap*)malloc(N*sizeof(heap));
//hp = malloc(N*sizeof(*hp)) de olabilirdi ayni sey
printf("ilk tanimlanma hali \n");
for(int i=0;i<N;i++){
hp[i].data = rand()%99 + 1;
printf("%d ",hp[i].data);
}
printf("\n sonrasi ");
max_heap(hp,N-1);
for(int i = 0 ;i<N;i++){
printf("%d ",hp[i].data);
}

free(hp);
hp = NULL;

 

}
