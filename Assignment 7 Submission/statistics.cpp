#include <chrono>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
using namespace std;
using namespace std::chrono;

int* gen(int n){
    int *ret = new int[n];
    srand(time(NULL));
    for(int i=0; i<n; i++) ret[i] = rand();
    return ret;
}

void mergeSort(int a[], int l, int r){

    if(l>=r) return;

    int m = (l+r)/2;
    mergeSort(a,l,m);
    mergeSort(a,m+1,r);

    int n1,n2;
    n1 = m-l+1;
    n2 = r-m;

    int t1[n1],t2[n2];
    for(int i=0; i<n1; i++) t1[i] = a[l+i];
    for(int i=0; i<n2; i++) t2[i] = a[m+1+i];

    int i=0,j=0,k=l;

    while(i<n1 || j<n2){

        if(i<n1 && j<n2) {
            if(t1[i]<=t2[j]) a[k++] = t1[i++];
            else a[k++] = t2[j++];
        }
        else if(i<n1) a[k++] = t1[i++];
        else if(j<n2) a[k++] = t2[j++];
    }
}

void swp(int &a, int &b){
    int t = a;
    a = b;
    b = t;
}

void quickSort(int a[], int l, int r){

    if(l>=r) return;

    int cnt = r-l+1;
    int p = (rand() % cnt) + l;

    cnt = 0;
    for(int i=l; i<=r; i++) {
        if(a[i]<=a[p]) cnt++;
    }
    int m = l+cnt-1;
    swp(a[p],a[m]);

    int j = m+1;

    for(int i=l; i<m; i++) {
        if(a[i]<=a[m]) continue;
        for( ; j<=r; j++) {
            if(a[j]<=a[m]) {
                swp(a[i],a[j]);
                j++;
                break;
            }
        }
    }
    quickSort(a,l,m-1);
    quickSort(a,m+1,r);
}

long long averageCase(int n,int key) {

    int *ara;
    long long sum;
    auto start = system_clock::now();
    auto stop = system_clock::now();
    auto duration = duration_cast<nanoseconds>(stop-start);

    sum = 0;

    for(int i=0; i<5; i++) {
        ara = gen(n);
        start = system_clock::now();

        if(key==1) mergeSort(ara,0,n-1);
        else quickSort(ara,0,n-1);

        stop = system_clock::now();
        duration = duration_cast<nanoseconds>(stop-start);
        sum += (long long int) duration.count();
    }
    return (sum/5);

}

long long bestCase(int n,int key) {

    int *ara;
    long long sum;
    auto start = system_clock::now();
    auto stop = system_clock::now();
    auto duration = duration_cast<nanoseconds>(stop-start);

    sum = 0;

    for(int i=0; i<5; i++) {
        ara = gen(n);
        sort(ara,ara+n);

        start = system_clock::now();

        if(key==1) mergeSort(ara,0,n-1);
        else quickSort(ara,0,n-1);

        stop = system_clock::now();
        duration = duration_cast<nanoseconds>(stop-start);
        sum += (long long int) duration.count();
    }
    return (sum/5);
}

long long worstCase(int n,int key) {

    int *ara;
    long long sum;
    auto start = system_clock::now();
    auto stop = system_clock::now();
    auto duration = duration_cast<nanoseconds>(stop-start);

    sum = 0;

    for(int i=0; i<5; i++) {
        ara = gen(n);
        sort(ara,ara+n);
        reverse(ara,ara+n);

        start = system_clock::now();

        if(key==1) mergeSort(ara,0,n-1);
        else quickSort(ara,0,n-1);

        stop = system_clock::now();
        duration = duration_cast<nanoseconds>(stop-start);
        sum += (long long int) duration.count();
    }
    return (sum/5);

}

int main()
{
    int ns[] = {10,100,1000,3000,5000,8000,10000,1000000};
    int n;

    for(int i=0; i<8; i++) {

        n = ns[i];

        printf("Number of elements: %d\n\n",n);

        printf("Merge Sort: \n");
        printf("average case: %lld\n",averageCase(n,1));
        printf("sorted case: %lld\n",bestCase(n,1));
        printf("reverse sorted case: %lld\n\n",worstCase(n,1));

        printf("Quick Sort: \n");
        printf("average case: %lld\n",averageCase(n,2));
        printf("sorted case: %lld\n",bestCase(n,2));
        printf("reverse sorted case: %lld\n\n",worstCase(n,2));
        printf("\n");
    }
}

