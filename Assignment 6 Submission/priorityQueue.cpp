#include <iostream>
using namespace std;
#define null -1

class MaxHeap{
    int *a,ase,sz;
    void swap(int &aa, int &bb){
        int t = aa;
        aa = bb;
        bb = t;
    }
    void HeapifyUp(int pos){
        int m=(pos-1)/2;
        if(a[pos]>a[m]){
            swap(a[pos],a[m]);
            HeapifyUp(m);
        }
    }
    void HeapifyDown(int pos){
        int c1=pos*2+1;
        int c2=c1+1;
        
        if(c1>=ase) return;
        else if(c2>=ase){
            if(a[pos]<a[c1]) swap(a[pos],a[c1]);
            return;
        }
        if(a[pos]<a[c1] || a[pos]<a[c2]) {
            if(a[c1]>a[c2]) {
                swap(a[pos],a[c1]);
                HeapifyDown(c1);
            }
            else{
                swap(a[pos],a[c2]);
                HeapifyDown(c2);
            }
        }
    }
public:
    MaxHeap(){
        a=new int[10];
        ase=0;
        sz=10;
    }
    int size(){
        return ase;
    }
    void insert(int val){
        resize();
        a[ase]=val;
        ase++;
        HeapifyUp(ase-1);
    }
    int getMax(){
        if(ase==0) return null;
        else return a[0];
    }
    int extractMax(){
        if(ase==0) return null;
        int ret=a[0];
        a[0]=a[ase-1];
        ase--;
        resize();
        HeapifyDown(0);
        return ret;
    }
    void increase(int pos,int newKey){
        a[pos]=newKey;
        HeapifyUp(pos);
    }
    void decrease(int pos,int newKey){
        a[pos]=newKey;
        HeapifyDown(pos);
    }
    void resize(){
        if(sz==ase) sz+=10;
        else if(sz-ase>10) sz-=10;
        else return;
        realloc(a, sz * sizeof(int));
    }
    void print(){
        //printf("Printing Queue: number of elements %d heap size %d\n",ase,sz);
        for(int i=0; i<ase; i++)
            printf("%d ",a[i]);
        printf("\n");
    }
    bool empty(){
        if(ase==0) return true;
        else return false;
    }
    ~MaxHeap(){
        delete[] a;
    }
};

class priorityQueue{
    MaxHeap *heap;
public:
    priorityQueue(){
        heap = new MaxHeap();
    }
    void insert(int x){
        heap->insert(x);
    }
    int findMax(){
        return heap->getMax();
    }
    int extractMax(){
        return heap->extractMax();
    }
    void increaseKey(int pos,int newKey){
        if(pos>=0 and pos<heap->size()) heap->increase(pos,newKey);
    }
    void decreaseKey(int pos,int newKey){
        if(pos>=0 and pos<heap->size()) heap->decrease(pos,newKey);
    }
    void print(){
        printf("Printing Priority Queue: size=%d\n",heap->size());
        heap->print();
    }
    ~priorityQueue(){
        delete heap;
    }
};

int main()
{
    priorityQueue lol;
    while(1){
        cout << "Menu" << endl;
        cout << "1. Insert" << endl;
        cout << "2. Find Max" << endl;
        cout << "3. Extract Max" << endl;
        cout << "4. Increase Key" << endl;
        cout << "5. Decrease Key" << endl;
        cout << "6. Print" << endl;
        cout << "7. Exit" << endl;
        cout << endl;
        
        int k,a,b;
        cin >> k;
        
        if(k==1) {
            cout << "Enter number to insert" << endl;
            cin >> a;
            lol.insert(a);
        }
        else if(k==2) {
            cout << "Max number " << lol.findMax() << endl;
        }
        else if(k==3) {
            cout << "Max number " << lol.extractMax() << endl;
        }
        else if(k==4) {
            cout << "Enter position and final value" << endl;
            cin >> a >> b;
            lol.increaseKey(a,b);
        }
        else if(k==5) {
            cout << "Enter position and final value" << endl;
            cin >> a >> b;
            lol.decreaseKey(a,b);
        }
        else if(k==6) {
            lol.print();
        }
        else break;
        cout << endl;
    }
    return 0;
}
