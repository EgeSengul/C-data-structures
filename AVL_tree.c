#include <stdio.h>
#include <stdlib.h>

typedef struct node{
int key;
struct node *left;
struct node *right;
int height;
}node;


node* insert(node *root,int key);
node*  makenode(int key);
int height(node *root);
node* delete_node(node *root,int key);
node* inordersuccsesor(node *root);
int get_balance(node *root);
node* rebalance(node *root,int diff);
int max(int a , int b);
node* rotate_left(node *root);
node* rotate_right(node *root);
void yazdir(node *root);
node* f_free(node *root);
int main(){//mainddeki test icin yapay zekadan edge case degerleri istedim mainde onlari denedim

node *root = NULL;
int datas[] = {40, 20, 60, 10, 30, 50, 70, 5, 15, 25, 27};
int n = sizeof(datas)/sizeof(datas[0]);
int i;
for(i = 0 ;i<n;i++){
root = insert(root,datas[i]);
}
printf("ilk cikti : \n");
yazdir(root);
printf("\n");
root = delete_node(root,50);
root = delete_node(root,70);
root = delete_node(root,20);

printf("silme sonrasi : \n");
yazdir(root);

root = f_free(root);

}



int height(node *root){
return (root == NULL) ? -1 : root->height; //structta height degiskeni var yoksa zaten surekli en dibe inip tekrar tekrar bakmak sacma
}//eofu

node* makenode(int key){
node *yeni = malloc(sizeof(node));
yeni->key = key;
yeni->left = NULL;
yeni->right = NULL;
yeni->height = 0;
return yeni;
}//eofu

int get_balance(node *root){
return height(root->left) - height(root->right); //boyle yapma sebebim root = NULL ise 0 dondurmesi gerekiyor ama  NULL->  seg fault demek o yuzden fonksiyon cagiriyorum yine
//if(height(root->left) > height(root->right)) return height(root)-height(root->left);
//else return (height(root)-height(root->right))*-1;
}//eofu
int max (int h1,int h2){
return (h1>h2) ? h1:h2;
}//eofu

node* inordersuccesor(node *root){
while(root->left != NULL) root=root->left;
return root;
}

node* rotate_right(node *root){
node *x = root;
node *y = root->left;
node *gecici = y->right;
y->right = x;
x->left = gecici;
x->height = 1 + max(height(x->left),height(x->right));
y->height = 1 + max(height(y->left),height(y->right));
return y; //yeni root
}
node *rotate_left(node *root){
node *x = root;
node *y = root->right;
node *gecici = y->left;
y->left = x;
x->right = gecici;
x->height = 1 + max(height(x->left),height(x->right));
y->height = 1 + max(height(y->left),height(y->right));
return y;
}//eofu

node* rebalance(node *root,int diff){//diff>0   sol-sag>0   sol>sag  mantigi iste sola yatik mesela
if(diff>0 && get_balance(root->left) != -1){ // zaten bu fonksiyona girdi ise cocukta bir sey olmma olasiligi yok yani ya fark -1'dir yan V olmustur lr  gelir ya da fark 0 veya 1'dir ll gelir digerleri de ayni mantik olacak
root = rotate_right(root);
return root;
}//LL
if(diff>0 && get_balance(root->left) == -1){//LR
root->left = rotate_left(root->left);
root =  rotate_right(root);
return root;
}//sollar burada bitti
if(diff<0 &&  get_balance(root->right) == -1){//RR
root=rotate_left(root);
return root;
}
if(diff<0 && get_balance(root->right) != -1){//RL
root->right = rotate_right(root->right);
root = rotate_left(root);
return root;
}
return root;//derleyici bu adam %100 node* donmuyor diye aglamamasi icin koydum bunu
}//eofu

node *insert (node *root,int key){
if(root==NULL) return makenode(key);

if(root->key > key) root->left = insert(root->left,key);

else  root->right = insert(root->right,key);

root->height= 1+ max(height(root->left),height(root->right));
int fark = get_balance(root);
if(abs(fark)>1) root = rebalance(root,fark);
return root;
}//eofu



node* delete_node(node *root,int key){
if(root==NULL) return NULL;
if(key > root->key) root->right = delete_node(root->right,key);
else if( key < root->key) root->left = delete_node(root->left,key);
else{//key == root->key
if(root->left == NULL){
node *yeni = root->right;
free(root);
return yeni;
}//sol null ise sagda deger varsa sagi return edince yukaridaki if veya else ifteki bir stacke geri donup  (orn) root->right = delete_node(root->right,key)   == root->right = yeni;   dogurdan baglandi 
//eger hic cocuk yoksa zaten yeni NULLdur ucu nulla baglanir.
//bunu buraya yazma sebebim algoritmanin estetikliginin asiri hosuma gitmesi
else if (root->right == NULL){//bu da ayni mantik zaten
node *yeni = root->left;
free(root);
return yeni;
}

//buraya gelmedi ise garanti iki cocuk
node *succesor = inordersuccesor(root->right);
root->key = succesor->key;
root->right = delete_node(root->right,succesor->key);
return root;
}//else

root->height = 1 + max(height(root->left),height(root->right));
int fark = get_balance(root);
if(abs(fark)>1) root = rebalance(root,fark);
return root;
}//eofu

void yazdir(node *root){
if(root==NULL) return;
printf("%d ",root->key);
yazdir(root->left);
yazdir(root->right);
}

node* f_free(node *root){
if(root==NULL) return NULL;
f_free(root->left);
f_free(root->right);
free(root);
root = NULL;
return root;
}
