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

void averageCase(int *ara,int n,int key) {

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
    printf("Time taken to finish: %lld nanoseconds\n",sum/5);

}

void bestCase(int *ara,int n,int key) {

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
    printf("Time taken to finish: %lld nanoseconds\n",sum/5);
}

void worstCase(int *ara,int n,int key) {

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
    printf("Time taken to finish: %lld nanoseconds\n",sum/5);

}

int main()
{
    int choice, n=0, t, *ara;
    long long sum;
    auto start = system_clock::now();
    auto stop = system_clock::now();
    auto duration = duration_cast<nanoseconds>(stop-start);

    while(1)
    {
        printf("1. Generate average case\n");
        printf("2. Generate best case\n");
        printf("3. Generate worst case\n");
        printf("4. Apply Merge sort\n");
        printf("5. Apply Quicksort\n");
        printf("6. Print array\n");
        printf("7. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch(choice)
        {
        case 1:
            printf("\n");
            printf("Number of elements: ");
            scanf("%d", &n);
            printf("Type of sort: 1.Merge sort 2. Quick sort\n");
            scanf("%d",&t);

            averageCase(ara,n,t);
            printf("\n");
            break;

        case 2:
            printf("\n");
            printf("Number of elements: ");
            scanf("%d", &n);
            printf("Type of sort: 1.Merge sort 2. Quick sort\n");
            scanf("%d",&t);

            bestCase(ara,n,t);
            printf("\n");
            break;

        case 3:
            printf("\n");
            printf("Number of elements: ");
            scanf("%d", &n);
            printf("Type of sort: 1.Merge sort 2. Quick sort\n");
            scanf("%d",&t);

            worstCase(ara,n,t);
            printf("\n");
            break;

        case 4:
            printf("\n");
            printf("Applying merge sort\n");

            printf("Number of elements: ");
            scanf("%d", &n);
            printf("Enter the elements: ");

            ara = new int[n];
            for(int i=0; i<n; i++) scanf("%d",&ara[i]);

            start = system_clock::now();
            mergeSort(ara,0,n-1);
            stop = system_clock::now();
            duration = duration_cast<nanoseconds>(stop-start);
            sum = (long long int) duration.count();

            printf("\nSorted array:\n");
            for(int i=0; i<n; i++) printf("%d ",ara[i]);
            printf("\n");
            printf("Time taken to finish: %lld nanoseconds\n\n",sum);
            break;

        case 5:
            printf("\n");
            printf("Applying merge sort\n");

            printf("Number of elements: ");
            scanf("%d", &n);
            printf("Enter the elements: ");

            ara = new int[n];
            for(int i=0; i<n; i++) scanf("%d",&ara[i]);

            start = system_clock::now();
            quickSort(ara,0,n-1);
            stop = system_clock::now();
            duration = duration_cast<nanoseconds>(stop-start);
            sum = (long long int) duration.count();

            printf("\nSorted array:\n");
            for(int i=0; i<n; i++) printf("%d ",ara[i]);
            printf("\n");
            printf("Time taken to finish: %lld nanoseconds\n\n",sum);
            break;

        case 6:
            printf("\n");
            if(n==0) break;
            printf("Array\n");
            for(int i=0; i<n; i++) printf("%d ",ara[i]);
            printf("\n\n");
            break;
        }
        if(choice==7) break;
    }
}

