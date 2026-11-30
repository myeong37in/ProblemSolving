/*
사대 좌표를 오름차순으로 정렬하면

특정 동물 좌표에 대해 그와 가장 가까운 왼쪽에 있는 사대와 오른쪽에 있는 사대 하나씩만 보면 됨

upper_bound로 찾으면 될 듯
*/

#include <iostream>
#include <vector>
#include <algorithm>

int main(int argc, char* argv[]){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int M, N, L;
    std::cin >> M >> N >> L;

    std::vector<int> vec(M);
    for (int i = 0; i < M; i++) {
        std::cin >> vec[i];
    }

    std::sort(vec.begin(), vec.end());

    int ans = 0;
    int x, y;
    for (int i = 0; i < N; i++) {
        std::cin >> x >> y;
        int r_idx = std::upper_bound(vec.begin(), vec.end(), x) - vec.begin();
        int l_idx = r_idx - 1;

        // 오른쪽에 사대가 없는 경우
        if (r_idx >= M) {
            ans += L >= (x - vec[l_idx]) + y;
        }
        // 왼쪽에 사대가 없는 경우
        else if (l_idx < 0) {
            ans += L >= (vec[r_idx] - x) + y;
        }
        else {
            ans += (L >= (x - vec[l_idx]) + y) || (L >= (vec[r_idx] - x) + y);
        }
    }

    std::cout << ans;

    return 0;
}