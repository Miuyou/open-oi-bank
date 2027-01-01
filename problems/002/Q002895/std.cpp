#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int tr[N][26], ed[N], tot = 2;
void insert(const string &s, int x)
{
    for (char c : s)
    {
        int &y = tr[x][c - 'a'];
        if (!y)
            y = ++tot;
        x = y;
    }
    ++ed[x];
}
long long countpair(const string &s)
{
    int k = s.size(), x = 1;
    vector<int> a(k + 1);
    for (int i = 0; i < k; ++i)
    {
        x = tr[x][s[i] - 'a'];
        if (!x)
            break;
        a[i + 1] = ed[x];
    }
    long long ans = 0;
    x = 2;
    for (int i = k - 1; i > 0; --i)
    {
        x = tr[x][s[i] - 'a'];
        if (!x)
            break;
        ans += 1LL * a[i] * ed[x];
    }
    return ans;
}
int main()
{
    int n, m, q;
    string s;
    cin >> n >> m >> q;
    while (n--)
    {
        cin >> s;
        insert(s, 1);
    }
    while (m--)
    {
        cin >> s;
        reverse(s.begin(), s.end());
        insert(s, 2);
    }
    while (q--)
    {
        cin >> s;
        cout << countpair(s) << "\n";
    }
}
