/*
간단한 BFS
*/

#include <iostream>
#include <vector>
#include <queue>

struct State {
    int r, c, dir, cost;
};

int N, M; // N -> row, M -> col

int sr, sc, sdir, er, ec, edir;

// 동쪽이 0, 서쪽이 1, 남쪽이 2, 북쪽이 3
std::vector<int> dr = {0, 0, 1, -1};
std::vector<int> dc = {1, -1, 0, 0};

std::vector<std::vector<int>> board;

std::vector<std::vector<std::vector<bool>>> visited;

static int bfs() {
    std::queue<State> q;
    q.push({sr, sc, sdir, 0});
    visited[sr][sc][sdir] = true;

    while (!q.empty()) {
        const auto [cr, cc, cdir, cost] = q.front();
        q.pop();

        if (cr == er && cc == ec && cdir == edir) {
            return cost;
        }

        // Go k
        for (int k = 1; k <= 3; k++) {
            int nr = cr + dr[cdir] * k;
            int nc = cc + dc[cdir] * k;

            if (nr < 0 || nr >= N || nc < 0 || nc >= M) {
                break;
            }

            if (visited[nr][nc][cdir]) {
                continue;
            }

            // 이 칸을 못 가면 그 뒤로도 못 감
            if (board[nr][nc]) {
                break;
            }

            q.push({nr, nc, cdir, cost + 1});
            visited[nr][nc][cdir] = true;
        }

        // Turn dir
        if (cdir == 0 || cdir == 1) { // 동(0), 서(1) -> 남(2), 북(3)
            if (!visited[cr][cc][2]) {
                q.push({cr, cc, 2, cost + 1});
                visited[cr][cc][2] = true;
            }
            if (!visited[cr][cc][3]) {
                q.push({cr, cc, 3, cost + 1});
                visited[cr][cc][3] = true;
            }
        }
        else { // 남(2), 북(3) -> 동(0), 서(1)
            if (!visited[cr][cc][0]) {
                q.push({cr, cc, 0, cost + 1});
                visited[cr][cc][0] = true;
            }
            if (!visited[cr][cc][1]) {
                q.push({cr, cc, 1, cost + 1});
                visited[cr][cc][1] = true;
            }
        }
    }

    return -1;
}

int main(int argc, char* argv[]){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> M;

    board.assign(N, std::vector<int> (M));
    visited.assign(N, std::vector<std::vector<bool>> (M, std::vector<bool> (4))); // 4방향까지

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            std::cin >> board[i][j];
        }
    }

    std::cin >> sr >> sc >> sdir >> er >> ec >> edir;
    // 0-based
    sr--; sc--; sdir--; er--; ec--; edir--;

    std::cout << bfs();

    return 0;
}