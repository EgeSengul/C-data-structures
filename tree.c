#include <stdio.h>
#include <stdlib.h>

typedef struct Tree{

int data;
struct Tree *left;//kucuk
struct Tree *right;//buyuk

/*
       50
   40     60
20   30|40   70 gibi gibi


*/



}Tree;

Tree* tree_olustur(int n){

Tree *yeni;
yeni = (Tree*) malloc(sizeof(Tree));
yeni->data = n;
yeni->left = NULL;
yeni->right = NULL;


return yeni;



}

Tree* ekle(Tree *root,int veri){

if(root==NULL){

return tree_olustur(veri);

}
else if(root->data > veri){

root->left =  ekle(root->left,veri);

}
else {root->right =  ekle(root->right,veri);//returnsuz de olur
}
return root;


}

void yazdir(Tree *root){
if(root==NULL) return;
printf("%d ",root->data); //kagit uzerinde cok hizli belli oluyor zaten yazinca mantigi basit bir ozyineleme
//ilk once adam kendisini yazip sola kadar gidiyo en sola kadar sonra adam NULL yiyince bir uste cikiyor
//bir ustteki eleman en son nerede kalmisti root->right fonkunda saga bakiyor onu yazdiriyor gidiyor
//onun soluna bakiyor yoksa (NULLsa) geri donuyor sonra o onceki de root->right fonku bittigi icin fonkun
//sonuna geldigi icin stackten dusuyor diye diye roota kadar geri geliyor root da en son
//root->left fonksiyonunu BITIRMISTI YANI ADAM root->right fonkunda adam bir saga gidiyor sonra o saga gittikten sonra
//yeni acilan fonk en sola kadar kontrol ediyor vs vs basit yani
 yazdir(root->left);
 yazdir(root->right);

}




Tree* mindeger(Tree *root){

while(root->left != NULL){
root = root->left;
}
return root;

}




Tree* sil(Tree *root,int x){//x = silinecek

if(root == NULL) return NULL;
if(root->data > x){//x'e ulasmak icin burada mantiken kucuge sola gitmem lazim
root->left = sil(root->left,x);
}
else if(root->data<x){//mantiken x'e ulasmak icin buyuge saga gitmem lazim
root->right = sil(root->right,x);
}
else{//root->data = x durumu

if(root->left == NULL){//mantik su root->right eger bossa NULLdur(oyle atadik) bir bok degismez ama eger
//root->right dolu ise zaten yukaridaki ifte kalmis olacak son stack gidecek root->left veya 
//root->right = temp olacak en son orada kaldi cunku al sana baglama
//eger zaten root->left == NULL ve root->right == NULL ikisi de false ise bu adamin iki cocougu vardir
//ekstra kontrole gerek yok yani else if(root->left != NULL && root->right != NULL diye cunku
//adam oraya varabildiyse retunr temp vs yemedi ise adam zaten iki cocukludur bu  kadar basit;
Tree *temp = root->right;
free(root);
return temp;
}
else if (root->right == NULL){
Tree *temp = root->left;
free(root);
return temp;

}

Tree *yeniveliaht = mindeger(root->right);
root->data = yeniveliaht->data;
root->right=sil(root->right,yeniveliaht->data);

}//else
return root;
}

int dugum_sayisi (Tree *root){
if(root==NULL) return 0;//burada root dongu icinde root->left->right->left de olabilir
return 1+dugum_sayisi(root->left)+dugum_sayisi(root->right);




}

int max (int a,int b){

return (a>b) ? a:b;

}

int derinlik(Tree *root){

if(root==NULL){
return -1;
}
int sol = derinlik(root->left);
int sag = derinlik(root->right);

return 1+max(sol,sag);
}


Tree* f_free(Tree *root){
if(root==NULL){
return NULL;
}
root->left = f_free(root->left);
root->right = f_free(root->right);
free(root); 
root = NULL;
return root;
}




int main(){



Tree *root=NULL;
root=ekle(root,50);
root=ekle(root,30);
root=ekle(root,70);
root=ekle(root,20);
root=ekle(root,40);
root=ekle(root,60);
root=ekle(root,80);
yazdir(root);
root = sil(root,50);
printf("\n");
yazdir(root);
int sayac = derinlik(root);
int dugum_sayi = dugum_sayisi(root);
printf("\n derinlik :%d ",sayac);
printf("\n dugum sayisi : %d",dugum_sayi);
//normalde sadece rootu ilk atadigim zaman haric root= yazmama gerek yok! sadece
//rootu ilk  seferde root = yaziyorum ki root null olmasin artik ama ondan sonra gerek yok
//cunku fonksiyon root gonderiyor cikti olarak en sonda rescursive fonksiyon kapaninca en sondaki 
//fonksiyon yani ilk acilan fonksiyon return olarak yine root'u gonderiyor root=root geliyor hicbir farki yok
//yani
root = f_free(root);








}
