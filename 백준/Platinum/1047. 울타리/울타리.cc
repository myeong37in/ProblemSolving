/*
울타리의 네 꼭짓점을 정하면 그리디로 나무 수 계산 가능

남는 나무의 min_x, min_y, max_x, max_y에 맞춰 울타리 건설

울타리 정하면 밖의 나무는 베고 안쪽의 나무는 베었을 때 길이가 큰 순으로 베면 최적

O(N^5)
*/

#include <iostream>
#include <vector>
#include <algorithm>

struct Tree {
    int x, y, len;
};

int main(int argc, char* argv[]){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;

    std::vector<Tree> trees(N);
    std::vector<int> x_coords(N), y_coords(N);
    int x, y, len;
    for (int i = 0; i < N; i++) {
        std::cin >> x >> y >> len;
        trees[i] = {x, y, len};
        x_coords[i] = x;
        y_coords[i] = y;
    }

    std::sort(trees.begin(), trees.end(), [](const auto& a, const auto& b) {
        return a.len > b.len;
    });
    std::sort(x_coords.begin(), x_coords.end());
    std::sort(y_coords.begin(), y_coords.end());

    int ans = N;
    for (int l = 0; l < N; l++) {
        for (int r = l; r < N; r++) {
            for (int b = 0; b < N; b++) { // bottom
                for (int t = b; t < N; t++) { // top
                    int min_x = x_coords[l];
                    int max_x = x_coords[r];
                    int min_y = y_coords[b];
                    int max_y = y_coords[t];

                    int total_len = 2 * ((max_x - min_x) + (max_y - min_y));

                    int cut_cnt = 0;
                    int len_sum = 0;
                    // 나무가 울타리 안에 없으면 베기
                    for (const auto& tree : trees) {
                        if (!(min_x <= tree.x && tree.x <= max_x && min_y <= tree.y && tree.y <= max_y)) {
                            cut_cnt++;
                            len_sum += tree.len;
                        }
                    }

                    if (cut_cnt >= ans) {
                        continue;
                    }

                    // 울타리 안에 있는 나무에 대해 필요한 수만큼 더 베기
                    for (const auto& tree : trees) {
                        // 길이 충족 시 끝
                        if (len_sum >= total_len || cut_cnt >= ans) {
                            break;
                        }

                        if ((min_x <= tree.x && tree.x <= max_x && min_y <= tree.y && tree.y <= max_y)) {
                            cut_cnt++;
                            len_sum += tree.len;
                        }
                    }

                    if (len_sum >= total_len) {
                        ans = std::min(ans, cut_cnt);
                    }
                }   
            }
        }
    }

    std::cout << ans;

    return 0;
}