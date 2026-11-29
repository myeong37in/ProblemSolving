/*
각 학생 키를 h_1, h_2, ..., h_n이라 하면
조를 나누지 않을 때(K = 1)의 답은 h_n - h_1
조가 두 개라면 가장 큰 인접한 키 차이 하나에 해당하는 값을 지울 때 최선
조를 K개 나누면 가장 큰 키 차이 K - 1개를 지울 수 있음
*/

#include <iostream>
#include <vector>
#include <algorithm>

int main(int argc, char* argv[]){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, K;
    std::cin >> N >> K;
    
    std::vector<int> diffs(N - 1);
    int prev, cur;
    std::cin >> prev;
    for (int i = 0; i < N - 1; i++) {
        std::cin >> cur;
        diffs[i] = cur - prev;
        prev = cur;
    }

    std::sort(diffs.begin(), diffs.end());

    int ans = 0;
    for (int i = 0; i < N - K; i++) {
        ans += diffs[i];
    }

    std::cout << ans;

    return 0;
}