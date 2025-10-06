#include<iostream>
#include<algorithm>
#include<chrono>
#include<random>
using namespace std;
using namespace std::chrono;

#define ll long long
#define max 500000000  // 2^63 - 1 = 9223372036854775807

ll* generate(int n) {

    random_device rd;
    default_random_engine generator(rd());
    uniform_int_distribution<ll> distribute(time(NULL),time(NULL) + max);

    ll *ara = new ll[n];
    for(int i=0; i<n; i++) ara[i] = distribute(generator);

    sort(ara,ara+n);
    return ara;
}

bool linear_search(ll* ara, int size, ll key) {

    for(int i=0; i<size; i++) {
        if(ara[i] == key) return true;
    }
    return false;
}

bool binary_search(ll* ara, int size, ll key) {

    int lo = 0, hi = size-1,mid;

    while(lo <= hi) {

        mid = (lo + hi) / 2;

        if(ara[mid] == key) return true;
        else if(ara[mid] > key) hi = mid - 1;
        else lo = mid + 1;
    }
    return false;
}

int main() {

    int n = 8;
    int Ns[] = {10,100,200,500,1000,2000,5000,10000,100000,1000000,10000000,100000000};

    ll *numbers;

    for(int i=0; i<n; i++) {

        numbers = generate(Ns[i]);;

        random_device rd;
        default_random_engine g(rd());
        uniform_int_distribution<ll> dist(numbers[0],numbers[ Ns[i]-1 ]);


        ll k;
        bool ansl = false,ansb = false;
        double avgl =0, avgb = 0;

        for(int j=0; j<5; j++) {

            k = dist(g);

            auto start = high_resolution_clock::now();
            ansl |= linear_search(numbers,Ns[i],k);

            auto stop = high_resolution_clock::now();
            auto duration = duration_cast<nanoseconds> (stop-start);

            avgl += duration.count();

            start = high_resolution_clock::now();
            ansb |= binary_search(numbers,Ns[i],k);

            stop = high_resolution_clock::now();
            duration = duration_cast<nanoseconds> (stop-start);

            avgb += duration.count();
        }
        cout << "Number of elements " << Ns[i] << endl;
        cout << "average for binary search " << avgb/5.0 << " found: " << ansb << endl;
        cout << "average for linear search " << avgl/5.0 << " found: " << ansl << endl;
        cout << endl;
    }
return 0;
}
