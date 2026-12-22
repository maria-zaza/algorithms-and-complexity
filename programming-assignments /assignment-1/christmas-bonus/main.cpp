#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long K;
    cin >> N >> K;

    vector< long long> p(N+1, 0);

    for (int i=1; i <= N; i++){
        cin >> p[i];
    }

    vector<int> R(N+1, 0);
    vector< long long> tails;
    for (int i=N; i>= 1; i--){
        long long value = -p[i];
        int pos = lower_bound(
            tails.begin(), tails.end(), value
        ) - tails.begin();

        R[i] = pos +1;  
        
        int currentSize = tails.size();

        if (pos == currentSize){
            tails.push_back(value);
        } else {
            tails[pos] = value;
        }
    }

    tails.clear();
    int answer = 0;

    for (int i = 1; i <= N; i++){
        int before = lower_bound(
            tails.begin(), tails.end(), p[i] + K
        ) - tails.begin();

        answer = max(answer, before + R[i]);

        int pos = lower_bound(
            tails.begin(), tails.end(), p[i]
        ) - tails.begin();

        int currentSize = tails.size();

        if (pos == currentSize){
            tails.push_back(p[i]);
        } else {
            tails[pos] = p[i];
        }
    }

    cout << answer << '\n';

    return 0;
}