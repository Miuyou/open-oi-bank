#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = 320;
long long a[N], s[M][M], p[M][M];
int b;
void change(int i, long long x)
{
    for (int d = 1; d <= b; ++d)
    {
        int r = i % d;
        s[d][r] += x - a[i];
        p[d][r] += x * x - a[i] * a[i];
    }
    a[i] = x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    b = sqrt(n);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        change(i, x);
    }
    while (q--)
    {
        int op, d, r;
        cin >> op >> d >> r;
        if (op == 1)
        {
            change(d, r);
            continue;
        }
        int u = r ? r : d, m = (n - u) / d + 1;
        long long sum = 0, sq = 0;
        if (d <= b)
            sum = s[d][r], sq = p[d][r];
        else
        {
            for (int i = u; i <= n; i += d)
            {
                sum += a[i];
                sq += a[i] * a[i];
            }
        }
        cout << m * sq - sum * sum << "\n";
    }
}
