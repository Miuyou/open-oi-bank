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
bool ed[N];
int main()
{
    int n;
    string s;
    cin >> n;
    while (n--)
    {
        cin >> s;
        ed[insert(s)] = true;
    }
    build();
    for (int i = 1; i <= tot; ++i)
    {
        int x = q[i];
        ed[x] |= ed[fail[x]];
    }
    cin >> s;
    vector<int> ans;
    int x = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        x = tr[x][s[i] - 'a'];
        if (ed[x])
        {
            ans.push_back(i + 1);
            x = 0;
        }
    }
    cout << ans.size() << "\n";
    for (int i = 0; i < (int)ans.size(); ++i)
    {
        if (i)
            cout << " ";
        cout << ans[i];
    }
}
