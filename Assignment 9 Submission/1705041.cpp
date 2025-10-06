#include<bits/stdc++.h>
using namespace std;

struct Activity{
    int s,e;
    Activity() {}
    Activity(int a,int b){
        s = a;
        e = b;
    }
    Activity operator =(Activity b){
        s = b.s;
        e = b.e;
        return *this;
    }
};

void Sort(Activity ara[], int n){
    for(int i=0; i<n; i++){
        for(int j=i+1; j<n; j++){
            if(ara[i].e > ara[j].e || (ara[i].e==ara[j].e && ara[i].s>ara[j].s)){
                Activity temp = ara[i];
                ara[i] = ara[j];
                ara[j] = temp;
            }
        }
    }
}

int calc(Activity ara[], int n){

    Sort(ara,n);
    int ans[n],cnt=0,ct=-1;

    for(int i=0; i<n; i++){
        if(ara[i].s >= ct){
            ans[cnt] = i;
            ct = ara[i].e;
            cnt++;
        }
    }
    return cnt;
}

int len;
int N,soln_cnt,ct;
vector<int> temp;

void print(int p,Activity ara[]){

    if(p==len){
        if(temp.size()<N) return;

        soln_cnt++;
        cout << "Solution " << soln_cnt << " Count " << temp.size() << endl;
        for(int i=0; i<temp.size(); i++)  cout << "Activity " << i+1 << " : " << ara[temp[i]].s << " " << ara[temp[i]].e << endl;
        cout << endl;

        return;
    }
    if(ara[p].s>=ct){
        int pct = ct;

        temp.push_back(p);
        ct = ara[p].e;
        print(p+1,ara);

        temp.pop_back();
        ct = pct;
    }
    print(p+1,ara);
}

int main()
{
    int n;
    cin >> n;

    Activity ara[n];
    srand(time(NULL));

    for(int i=0; i<n; i++){

        int a,b;
        a = rand();
        b = rand();

        if(a>b) {
            int t=a;
            a = b;
            b = t;
        }
        ara[i] = Activity(a,b);
    }

    cout << "Activities:" << endl;
    for(int i=1; i<=n; i++) cout << "Activity " << i << " : " << ara[i-1].s << " " << ara[i-1].e << endl;
    cout << endl;


    len=n;
    soln_cnt=0;
    ct=-1;
    N=calc(ara,n);
    print(0,ara);

return 0;
}
