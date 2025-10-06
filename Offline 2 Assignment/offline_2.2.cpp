#include<iostream>
#include<chrono>
#include<ctime>
#include<cstdlib>
#include<algorithm>
using namespace std;
using namespace chrono;

vector<vector<char> > ans;
vector<char> temp;

char* gen(int n) {
    int k;
    char *ret;
    ret = new char[n];

    srand(time(0));

    for(int i=0; i<n; i++) {

        k = rand() % 62;

        if(k < 10) ret[i] = '0' + k;
        else if(k < 36) ret[i] = 'a' + (k - 10);
        else ret[i] = 'A' + (k - 36);
    }
    sort(ret,ret+n);
    return ret;
}

void rec(int i,char* ara,int n) {

    if(i==n) {
        ans.push_back(temp);
        return ;
    }

    temp.push_back(ara[i]);
    rec(i+1,ara,n);

    temp.pop_back();
    rec(i+1,ara,n);
}

int main() {

        int n;
        cin >> n;

        char *ara;
        ara = gen(n);

        ans.clear();

        auto start = high_resolution_clock::now();

        rec(0,ara,n);

        for(int i=0; i<ans.size(); i++) {
            cout << "{ " ;
            for(int j=0; j<ans[i].size(); j++) {
                cout << ans[i][j];
                if(j != ans[i].size() - 1) cout << ", " ;
            }
            cout << " }" << endl;
        }

        auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds> (stop - start);

        cout << "time needed for " << n << " elements: " << duration.count() << " microseconds" << endl;

return 0;
}
