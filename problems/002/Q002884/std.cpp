#include <bits/stdc++.h>
using namespace std;
vector<int> border(const string &s)
{
    int n = s.size();
    vector<int> f(n + 1);
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && s[i] != s[j])
            j = f[j];
        if (s[i] == s[j])
            ++j;
        f[i + 1] = j;
    }
    return f;
}
const int N = 300010;
int fa[N][19], d[N];
long long sum[N];
int main()
{
    string s;
    int q;
    cin >> s >> q;
    vector<int> f = border(s);
    for (int i = 1; i <= (int)s.size(); ++i)
    {
        fa[i][0] = f[i];
        d[i] = d[f[i]] + 1;
        sum[i] = sum[f[i]] + i;
        for (int j = 1; j < 19; ++j)
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
    }
    while (q--)
    {
        int x, g;
        scanf("%d%d", &x, &g);
        int b = (x - g) / 2;
        for (int j = 18; j >= 0; --j)
            if (fa[x][j] > b)
                x = fa[x][j];
        x = fa[x][0];
        printf("%d %lld\n", d[x], sum[x]);
    }
}
