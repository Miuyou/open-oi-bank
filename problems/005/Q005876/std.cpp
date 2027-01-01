#include <bits/stdc++.h>
using namespace std;
int f[2000010];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        m += x;
        ++f[m];
    }
    for (int i = m; i >= 1; --i)
        if (m % i == 0)
        {
            int c = 0;
            for (int j = i; j <= m; j += i)
                c += f[j];
            if (c >= k)
            {
                cout << i;
                break;
            }
        }
}
