#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
long long f[N][26];
char s[N];
int w[N], d[N], que[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m >> (s + 1);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    long long ans = 0;
    while (l < r)
    {
        int x = que[l++];
        f[x][s[x] - 'a'] += w[x];
        for (int j = 0; j < 26; ++j)
            ans = max(ans, f[x][j]);
        for (auto y : v[x])
        {
            for (int j = 0; j < 26; ++j)
                f[y][j] = max(f[y][j], f[x][j]);
            if (!--d[y])
                que[r++] = y;
        }
    }
    if (r < n)
        cout << "Infinity";
    else
        cout << ans;
}
