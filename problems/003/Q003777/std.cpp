#include <bits/stdc++.h>
using namespace std;
struct ac
{
    static const int N = 300010;
    int tr[N][26], fail[N], q[N], cnt[N], tot;
    void insert(const string &s)
    {
        int x = 0;
        for (char c : s)
        {
            int &y = tr[x][c - 'a'];
            if (!y)
                y = ++tot;
            x = y;
        }
        ++cnt[x];
    }
    void build()
    {
        int l = 1, r = 0;
        for (int i = 0; i < 26; ++i)
            if (tr[0][i])
                q[++r] = tr[0][i];
        while (l <= r)
        {
            int x = q[l++];
            cnt[x] += cnt[fail[x]];
            for (int i = 0; i < 26; ++i)
            {
                int y = tr[x][i];
                if (y)
                {
                    fail[y] = tr[fail[x]][i];
                    q[++r] = y;
                }
                else
                    tr[x][i] = tr[fail[x]][i];
            }
        }
    }
};
ac a, b;
int f[1000010];
int main()
{
    int n, p;
    string s;
    cin >> n >> p;
    while (n--)
    {
        cin >> s;
        a.insert(s);
    }
    while (p--)
    {
        cin >> s;
        reverse(s.begin(), s.end());
        b.insert(s);
    }
    a.build();
    b.build();
    cin >> s;
    int m = s.size();
    for (int i = 0, x = 0; i < m; ++i)
    {
        x = a.tr[x][s[i] - 'a'];
        f[i] = a.cnt[x];
    }
    long long ans = 0;
    for (int i = m - 1, x = 0; i > 0; --i)
    {
        x = b.tr[x][s[i] - 'a'];
        ans += 1LL * f[i - 1] * b.cnt[x];
    }
    cout << ans;
}
