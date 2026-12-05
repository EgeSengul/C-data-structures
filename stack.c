#include <stdio.h>
#include <stdlib.h>

typedef struct stack{

int veri;
int boyut;
int top;//bu kodda top sonraki bos elemani gosterir o yuzden yazdirirken veya silerken top-1 kullanacagim burada
int *dizi;


}stack;

void init_stack(stack *s,int boyut);
void re_mem(stack *s);
void push(stack *s,int veri);
void pop(stack *s);
void peek(stack*s);





int main(){


stack s;
init_stack(&s,10);
push(&s,50);
push(&s,40);
push(&s,60);
push(&s,70);
peek(&s);
pop(&s);
peek(&s);








free(s.dizi);

}


void push (stack *s,int veri){
a:
if((s->top) < (s->boyut)){
s->dizi[s->top] = veri;
s->top += 1;
}
else {re_mem(s); goto a;}
}void init_stack(stack *s,int boyut){
s->dizi = (int*) malloc(boyut*sizeof(int));
if(s->dizi == NULL) {printf("yer acilamadi"); return;}
s->boyut = boyut;
s->top = 0;
}




void re_mem(stack *s){
int *tmp;
tmp = s->dizi;//int *
tmp = realloc(s->dizi,((s->boyut)*2+1)*sizeof(int));
if(tmp  == NULL)
{
printf("hata cikti yer ayrilamadi");
return;

}
s->dizi = tmp;
s->boyut = (s->boyut)*2 + 1;

}



void push (stack *s,int veri){
a:
if((s->top) < (s->boyut)){
s->dizi[s->top] = veri;
s->top += 1;
}
else {re_mem(s); goto a;}
}


void pop (stack *s){
if(s->top > 0 )s->top -= 1;
//return s->dizi[(s->top)];//burada direkt bir kucugu oldu top dolu elemandan sonraki bosu gosteriyordu mantiken cunku
}


void peek(stack *s){
printf("%d\n",s->dizi[(s->top)-1]);//burada sadece son elemani gosteriyor geciyor hala top dolu elemandan sonraki ilk bos eleman
}

