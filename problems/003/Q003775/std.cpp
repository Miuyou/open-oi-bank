#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int tr[N][26], fail[N], q[N], tot;
int insert(const string &s)
{
    int x = 0;
    for (char c : s)
    {
        int k = c - 'a';
        if (!tr[x][k])
            tr[x][k] = ++tot;
        x = tr[x][k];
    }
    return x;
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
int len[N];
int main()
{
    int n;
    cin >> n;
    string s;
    fill(len, len + N, 1000001);
    while (n--)
    {
        cin >> s;
        len[insert(s)] = s.size();
    }
    build();
    for (int i = 1; i <= tot; ++i)
    {
        int x = q[i];
        len[x] = min(len[x], len[fail[x]]);
    }
    cin >> s;
    int x = 0, l = 0;
    long long ans = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        x = tr[x][s[i] - 'a'];
        l = max(l, i - len[x] + 2);
        ans += i - l + 1;
    }
    cout << ans;
}
