#include <bits/stdc++.h>
using namespace std;
const int N = 500005;
int h[N], f[N], q[N];
long long a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &h[i]);
    while (m--)
    {
        int d, c, l = 0, r = 1;
        cin >> d >> c;
        for (int i = 1; i <= n; ++i)
            a[i] = h[i] + 1LL * c * i;
        q[0] = 1;
        for (int i = 2; i <= n; ++i)
        {
            while (q[l] < i - d)
                ++l;
            int p = q[l];
            f[i] = f[p] + (a[p] < a[i]);
            while (l < r)
            {
                int j = q[r - 1];
                if (f[j] < f[i] || (f[j] == f[i] && a[j] > a[i]))
                    break;
                --r;
            }
            q[r++] = i;
        }
        cout << f[n] << '\n';
    }
}
