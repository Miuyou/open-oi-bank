#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
char s[N];
int total, cnt, sz[N];
void dfs(int x, int fa)
{
    sz[x] = s[x] == '1';
    int k = 0;
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        if (sz[y])
            ++k;
    }
    if (sz[x] < total)
        ++k;
    if (k >= 2)
        ++cnt;
}
int main()
{
    int n;
    cin >> n >> (s + 1);
    total = count(s + 1, s + n + 1, '1');
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    if (cnt)
        cout << cnt << " 1";
    else if (total == 2)
        cout << "1 2";
    else
    {
        int x = 1;
        while (s[x] == '0')
            ++x;
        cout << 1 << " " << v[x].size() + 1;
    }
}
