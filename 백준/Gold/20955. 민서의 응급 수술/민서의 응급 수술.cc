/*
DSU

간선에서 두 정점의 집합이 이미 같다면 이 간선을 유지했을 때 사이클이 생기므로 자르기. 다르다면 간선을 유지하고 집합 합치기

작업 이후 포레스트에서 (집합의 개수 - 1)을 더하면 최소로 하나의 트리 완성 가능
*/

#include <iostream>
#include <vector>

std::vector<int> parent, ranks;

static int Find(int n) {
    if (parent[n] == n) {
        return n;
    }

    return parent[n] = Find(parent[n]);
}

static void Merge(int a, int b) {
    int pa = Find(a);
    int pb = Find(b);

    if (pa == pb) {
        return;
    }

    if (ranks[pa] < ranks[pb]) {
        std::swap(pa, pb);
    }

    parent[pb] = pa;

    if (ranks[pa] == ranks[pb]) {
        ranks[pa]++;
    }
}

int main(int argc, char* argv[]){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, M;
    std::cin >> N >> M;

    parent.resize(N + 1);
    ranks.resize(N + 1);

    for (int i = 1; i <= N; i++) {
        parent[i] = i;
    }

    int u, v;
    int tree_cnt = N;
    int cut_cnt = 0;
    for (int i = 0; i < M; i++) {
        std::cin >> u >> v;
        if (Find(u) == Find(v)) {
            cut_cnt++;
        }
        else {
            Merge(u, v);
            tree_cnt--;
        }
    }

    std::cout << cut_cnt + (tree_cnt - 1);

    return 0;
}