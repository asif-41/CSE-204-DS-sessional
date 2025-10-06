#include<iostream>
#include<chrono>
#include<ctime>
#include<cstdlib>
#include<algorithm>

using namespace std;
using namespace chrono;

int* gen(int n) {

    int *ret = new int[n];

    srand(time(0));
    for(int i=0; i<n; i++) ret[i] = rand();

    return ret;
}

void swp(int &a, int &b) {

    int bleh;

    bleh = a;
    a = b;
    b = bleh;
}

void insertionSort(int n,int* temp) {

    for(int i=1; i<n; i++) {

        int k = temp[i];
        int j = i-1;

        while(j>=0 && temp[j]>k) {
            temp[j+1] = temp[j];
            j--;
        }
        temp[j+1] = k;
    }
}

void selectionSort(int n,int* temp) {

    for(int i=0; i<n-1; i++) {

        int k = i;

        for(int j=i+1; j<n; j++) {
            if(temp[j] < temp[k]) k = j;
        }
        swp(temp[i],temp[k]);
    }
}

int main() {

    int ns[] = {10,50,100,200,500,1000,2000,5000,10000};

    for(int bleh = 0; bleh<9; bleh++) {

        int n,*ara;
        n = ns[bleh];

        auto start = high_resolution_clock::now();
        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<nanoseconds> (stop-start);

        {
            //average time
            long long suma = 0, sumb = 0;

            for(int i=0; i<10; i++) {

                ara = gen(n);

                start = high_resolution_clock::now();
                selectionSort(n,ara);
                stop = high_resolution_clock::now();

                duration = duration_cast<nanoseconds> (stop-start);

                suma += duration.count();

                ara = gen(n);

                start = high_resolution_clock::now();
                insertionSort(n,ara);
                stop = high_resolution_clock::now();

                duration = duration_cast<nanoseconds> (stop-start);

                sumb += duration.count();
            }

            cout << "number of elements " << n << " average time for selection sort: " << suma/10 << endl;
            cout << "number of elements " << n << " average time for insertion sort: " << sumb/10 << endl;
            cout << endl;

            //average time done
        }
        {
            //best time
            ara = gen(n);
            sort(ara,ara+n);

            start = high_resolution_clock::now();

            selectionSort(n,ara);

            stop = high_resolution_clock::now();
            duration = duration_cast<nanoseconds> (stop-start);

            cout << "number of elements " << n << " best time for selection sort: " << duration.count() << endl;

            start = high_resolution_clock::now();

            insertionSort(n,ara);

            stop = high_resolution_clock::now();
            duration = duration_cast<nanoseconds> (stop-start);

            cout << "number of elements " << n << " best time for insertion sort: " << duration.count() << endl;
            cout << endl;

            //best time done
        }
        {
            //worst time
            reverse(ara,ara+n);

            start = high_resolution_clock::now();

            selectionSort(n,ara);

            stop = high_resolution_clock::now();
            duration = duration_cast<nanoseconds> (stop-start);

            cout << "number of elements " << n << " worst time for selection sort: " << duration.count() << endl;

            reverse(ara,ara+n);

            start = high_resolution_clock::now();
            insertionSort(n,ara);
            stop = high_resolution_clock::now();
            duration = duration_cast<nanoseconds> (stop-start);

            cout << "number of elements " << n << " worst time for insertion sort: " << duration.count() << endl;
            cout << endl;

            //worst time done
        }
    }
return 0;
}
