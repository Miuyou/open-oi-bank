#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int tr[N][26], cnt[N], ed[N], tot;
void insert(const string &s)
{
    int x = 0;
    for (char c : s)
    {
        int &y = tr[x][c - 'a'];
        if (!y)
            y = ++tot;
        x = y;
        ++cnt[x];
    }
    ++ed[x];
}
string findk(string s, int k)
{
    int x = 0;
    for (char c : s)
    {
        x = tr[x][c - 'a'];
        if (!x)
            return "NONE";
    }
    if (cnt[x] < k)
        return "NONE";
    while (k > ed[x])
    {
        k -= ed[x];
        for (int i = 0; i < 26; ++i)
        {
            int y = tr[x][i];
            if (k > cnt[y])
                k -= cnt[y];
            else
            {
                x = y;
                s += 'a' + i;
                break;
            }
        }
    }
    return s;
}
int main()
{
    int n, q, k;
    string s;
    cin >> n >> q;
    while (n--)
    {
        cin >> s;
        insert(s);
    }
    while (q--)
    {
        cin >> s >> k;
        cout << findk(s, k) << "\n";
    }
}
