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
int ed[N], cnt[N];
int main()
{
    int n;
    string s;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        ed[i] = insert(s);
    }
    build();
    cin >> s;
    int x = 0;
    for (char c : s)
    {
        x = tr[x][c - 'a'];
        cnt[x]++;
    }
    for (int i = tot; i; --i)
        cnt[fail[q[i]]] += cnt[q[i]];
    int ans = 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += cnt[ed[i]] > 0;
        sum += cnt[ed[i]];
    }
    cout << ans << " " << sum;
}
