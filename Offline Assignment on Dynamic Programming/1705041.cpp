#include<iostream>
#include<vector>
using namespace std;

int max(int a,int b){
    if(a>=b) return a;
    else return b;
}

void calc(string a,string b,int n,int m){

    int dp[n+5][m+5];

    for(int i=0; i<n+2; i++)
        for(int j=0; j<m+2; j++) dp[i][j]=-1;

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){

            int aa,bb,cc;
            aa = max(0,dp[i-1][j]);
            bb = max(0,dp[i][j-1]);
            cc = max(0,dp[i-1][j-1]);

            if(a[i-1]==b[j-1]) cc++;

            dp[i][j]=max(aa,max(bb,cc));
        }
    }

    int i=n,j=m;
    vector<char> ans;

    while(i>0 || j>0){

        if(i>0 && dp[i][j]==dp[i-1][j]) i--;
        else if(j>0 && dp[i][j]==dp[i][j-1]) j--;
        else if(i>0 && j>0) {
            ans.push_back(a[i-1]);
            i--;
            j--;
        }
		else break;
    }

    cout << endl;
    cout << "LCS length: " << ans.size() << endl;
    for(int i=ans.size()-1; i>=0; i--) cout << ans[i];
    cout << endl;
}

int main()
{
    int n,m;
    string a,b;
    cin >> a >> b;

    n = a.size();
    m = b.size();

    calc(a,b,n,m);

return 0;
}
