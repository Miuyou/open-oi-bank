#include <bits/stdc++.h>
using namespace std;
long long val[200005], b[200005], ans[200005];
char mode[200005];

int main()
{
    int n;
    cin >> n >> val[0] >> (mode + 1);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a >> b[i];
        val[i] = val[i - 1] + a;
    }
    for (int i = n; i >= 1; --i)
    {
        long long x = val[i];
        if (i < n && mode[i + 1] == 'R')
            x = ans[i + 1];
        ans[i] = x + b[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << ' ';
    cout << '\n'
         << (mode[1] == 'R' ? ans[1] : val[0]);
}
