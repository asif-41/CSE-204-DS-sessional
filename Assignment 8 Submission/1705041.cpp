#include<bits/stdc++.h>
using namespace std;

class Disjoint_Set{
    int size;
    int *exist,*rnk,*parent;
public:
    Disjoint_Set(){
        size = 10;
        parent = new int[size];
        rnk = new int[size];
        exist = new int[size];
    }
    void Make_Set(int x){
        if(size <= x){
            size = x+10;
            parent = (int*)realloc(parent,size*sizeof(int));
            rnk = (int*)realloc(rnk,size*sizeof(int));
            exist = (int*)realloc(exist,size*sizeof(int));
        }
        if(exist[x]==1){
            cout << "Node already exists" << endl;
            return ;
        }
        parent[x] = x;
        rnk[x] = 1;
        exist[x] = 1;
    }
    int Find_Set(int x){
        if(x>=size || exist[x]==0) return -1;

        if(parent[x]==x) return x;
        else return parent[x] = Find_Set(parent[x]);
    }
    void Union(int u, int v){

        if((u>=size || exist[u]==0) || (v>=size || exist[v]==0)) return ;

        int a = Find_Set(u);
        int b = Find_Set(v);

        if(a==b) return;
        else if(a>b){
            int t = a;
            a = b;
            b =t;
        }

        if(rnk[a]>=rnk[b]){
            parent[b] = a;
            rnk[a] += rnk[b];
        }
        else{
            parent[a] = b;
            rnk[b] += rnk[a];
        }
    }
    void Print(int x){
        cout << "Set " << x << ": ";
        for(int i=1; i<size; i++){
            if(Find_Set(i)==x) cout << i << " ";
        }
        cout << endl;
    }
};

int main()
{
    Disjoint_Set ds;
    while(1){
        cout << "Menu" << endl;
        cout << "1. Make-Set" << endl;
        cout << "2. Find-Set" << endl;
        cout << "3. Union" << endl;
        cout << "4. Print" << endl;
        cout << "5. Exit" << endl;
        cout << endl;

        int n,u,v,ret;
        cin>>n;

        if(n==1){
            cout << "Enter the Number: " ;
            cin >> u;
            ds.Make_Set(u);
        }
        else if(n==2){
            cout << "Enter Number: ";
            cin >> u;
            ret = ds.Find_Set(u);
            if(ret != -1) cout << "Set Number: " << ret << endl;
            else cout << "Invalid Input!" << endl;
        }
        else if(n==3){
            cout << "Enter u and v: " << endl;
            cin >> u >> v;
            ds.Union(u,v);
        }
        else if(n==4){
            cout << "Enter Set: ";
            cin >> u;
            ds.Print(u);
        }
        else if(n==5){
            exit(1);
        }
        else continue;
        cout << endl;
    }
}
