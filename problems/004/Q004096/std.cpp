#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
int x[M], y[M];
bool used[N];
char s[N];
vector<int> v[N];
int dfs(int u)
{
    s[u] = '1';
    int sum = 1;
    for (int w : v[u])
    {
        if (s[w] == '0')
            sum += dfs(w);
    }
    return sum;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k >> (s + 1);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        v[x[i]].push_back(y[i]);
        v[y[i]].push_back(x[i]);
    }
    for (int i = 1; i <= k; ++i)
    {
        int id;
        scanf("%d", &id);
        if (used[x[id]] || used[y[id]])
        {
            cout << "BAD";
            return 0;
        }
        used[x[id]] = used[y[id]] = true;
    }
    int z = 0, c = 0;
    for (int i = 1; i <= n; ++i)
        z += s[i] == '1';
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '0')
            c += dfs(i) % 2;
    }
    cout << (k == (n - max(0, c - z)) / 2 ? "PROVED" : "OPEN");
}
