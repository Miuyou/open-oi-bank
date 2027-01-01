#include <bits/stdc++.h>
using namespace std;
void print(long long p, long long q)
{
    long long d = gcd(p, q);
    cout << p / d << " " << q / d << "\n";
}
long long a[3005], b[3005], cnt[3005];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        ++a[x];
    }
    for (int i = 1, x; i <= m; ++i)
    {
        scanf("%d", &x);
        ++b[x];
    }
    for (int i = 0; i <= d; ++i)
        for (int j = 0; j <= d; ++j)
            cnt[abs(i - j)] += a[i] * b[j];
    for (int i = 0; i <= d; ++i)
        print(cnt[i], 1LL * n * m);
}
