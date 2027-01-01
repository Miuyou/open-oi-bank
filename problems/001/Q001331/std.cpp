#include <bits/stdc++.h>
using namespace std;
long long a[200005];

int main()
{
    int n, q;
    string s;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> s;
    long long *p = a, ans = 0;
    int skip = 0;
    for (char op : s)
    {
        if (p == a + n || (op == 'C' && p == a + n - 1))
        {
            ++skip;
            continue;
        }
        if (op == 'A')
            ans += *p++;
        if (op == 'B')
            ans += (*p)++;
        if (op == 'C')
            ans += *++p;
        if (op == 'D')
            ans += ++*p;
    }
    cout << ans << ' ' << p - a + 1 << ' ' << skip;
}
