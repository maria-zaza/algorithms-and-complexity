#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N>> Q;

    vector<long long> prefix(N+1, 0);

    for (int i=1; i <= N; i++){
        long long g;
        cin >> g;
        prefix[i] = prefix[i-1] + g;
    }

    vector<int> lg(N+2, 0);

    for (int len = 2; len <= N+1; len++){
        lg[len] = lg[len/2] + 1;
    }

    int levels = lg[N+1]+1;

    vector<vector<long long>> st(
        levels,
        vector<long long>(N+1,0)
    );

    for (int i=0; i<=N; i++){
        st[0][i] = prefix[i];
    }

    for (int k=1; k<levels; k++){
        int length = 1 << k;
        int half = length/2;

        for (int i=0; i+length <= N+1; i++){

            st[k][i]=min(
                st[k-1][i],
                st[k-1][i+half]
            );
        }
    }

    for (int j=0; j<Q; j++){
        int t, a, b;
        cin >> t >> a >> b; 

        int left = t - b;

        if (left<0){
            left = 0;
        }

        int right = t - a;
        int length = right - left +1;
        int k = lg[length];
        int blockLength = 1 << k;

        long long minPrefix = min(
            st[k][left],
            st[k][right - blockLength + 1]
        );

        long long answer = prefix[t] - minPrefix;

        cout << answer << '\n';
    }

    return 0;
}