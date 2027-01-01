#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int tr[N][26], ed[N], cnt[N], tot;
string s[200010];
long long change(const string &t, int v)
{
    int x = 0;
    long long num = 0;
    for (char c : t)
    {
        num += ed[x];
        int k = c - 'a';
        if (!tr[x][k])
            tr[x][k] = ++tot;
        x = tr[x][k];
        cnt[x] += v;
    }
    ed[x] += v;
    return num + cnt[x] - (v == 1);
}
int main()
{
    int n, w;
    cin >> n >> w;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        if (i > w)
            ans -= change(s[i - w], -1);
        ans += change(s[i], 1);
        printf("%lld\n", ans);
    }
}
