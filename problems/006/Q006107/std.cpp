#include <bits/stdc++.h>
using namespace std;
const int N = 2000010;
int p[N], cnt, phi[N];
void init(int n)
{
    phi[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        if (!phi[i])
        {
            p[++cnt] = i;
            phi[i] = i - 1;
        }
        for (int j = 1; j <= cnt && p[j] <= n / i; ++j)
        {
            int x = p[j] * i;
            if (i % p[j] == 0)
            {
                phi[x] = phi[i] * p[j];
                break;
            }
            phi[x] = phi[i] * (p[j] - 1);
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    init(min(n, m));
    long long ans = 0;
    for (int i = 1; i <= min(n, m); ++i)
        ans += 1LL * phi[i] * (n / i) * (m / i);
    cout << ans;
}
