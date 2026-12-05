#include <stdio.h>
#include <stdlib.h>




typedef struct Node{

int data;
struct Node *next;



}Node;

Node* ilki_degistir (Node* root,int veri){

Node *yeni = malloc(sizeof(Node));

yeni->data = veri;
yeni->next = root;

return yeni;

}


Node* dugum_olustur(int n){

Node *yeni;
yeni = (Node*) malloc(sizeof(Node));
if(yeni==NULL) return NULL;
yeni->data= n;
yeni->next = NULL;


return yeni;




}
Node* sona_ekle(Node *head,int n){

Node *yeni,*buffer;
yeni = dugum_olustur(n);//dugum olustu yani vagon hazir
if(yeni == NULL) return head; 
if(head == NULL) return yeni;
buffer = head;


while(buffer->next != NULL){

buffer = buffer->next;//en sonuncu vagona kadar kontrol en sonuncu vagona gelindiginde whileden cik

}
buffer->next = yeni;

return head;

}

void yazdir(Node *head){

Node *buffer;
buffer = head;
while(buffer != NULL){//buffer->next != NULL yazdirirken calismaz cunku son elemanin nexti NULLdur yani son elemani yazdirmaz oyle yazarsam (denendi)
printf("%d ",buffer->data);
buffer = buffer->next;


}
}

Node* sil (Node *root,int veri){
Node *onceki = NULL;
Node *temp = root;
if(temp == NULL) {printf("linked list bos"); exit(0);}
while(temp !=  NULL && temp->data != veri){
onceki = temp;
temp = temp->next;
}

if(temp == NULL){printf("aranan eleman yoktur"); return root;}

if(onceki == NULL){
root = temp->next;
free(temp);
return root;
}
onceki->next = temp->next;
free(temp);
return root;

//zaten if girmedi ise onceki != NULL


}

Node* f_free(Node *root){
Node *onceki = NULL;
Node *temp = root;
while(temp != NULL){
onceki = temp;
temp = temp->next;
free(onceki);
}
root = NULL;
return root;
}





int main(){

Node *head=NULL;
head = sona_ekle(head,50);
sona_ekle(head,55);
sona_ekle(head,60);
head =sona_ekle(head,25);
head =sona_ekle(head,345);
head =sona_ekle(head,765);
head =sona_ekle(head,123);
head =sona_ekle(head,231);
yazdir(head);
printf("\n");
head = ilki_degistir(head,70);
printf("\n");
yazdir(head);
head = sil(head,70);
head = sil(head,765);
printf("\n");
yazdir(head);

head = f_free(head);
}
