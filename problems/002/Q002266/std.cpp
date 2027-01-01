#include <bits/stdc++.h>
using namespace std;
int a[40], p[20], n, m, k;
bool check(int s)
{
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
        {
            int d = (a[i] ^ a[j]) & s;
            if (!(d & (d - 1)))
                return false;
        }
    return true;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
            if (s[j] == '1')
                a[i] |= 1 << j;
    }
    for (int i = k; i < m; ++i)
        p[i] = 1;
    int cnt = 0, ans = 0;
    do
    {
        int s = 0;
        for (int i = 0; i < m; ++i)
            if (!p[i])
                s |= 1 << i;
        if (check(s) && ++cnt == 1)
            ans = s;
    } while (next_permutation(p, p + m));
    cout << cnt << "\n";
    if (cnt)
    {
        for (int i = 0; i < m; ++i)
            if (ans >> i & 1)
                cout << i + 1 << (--k ? ' ' : '\n');
    }
}
