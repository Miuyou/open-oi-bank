#include <bits/stdc++.h>
using namespace std;
const int P = 998244353;

int power(int x, long long n)
{
    int y = 1;
    while (n)
    {
        if (n & 1)
            y = 1LL * y * x % P;
        x = 1LL * x * x % P;
        n >>= 1;
    }
    return y;
}

const int M = 200000 + 10;
int v[M];

int main()
{
    int m, d, r;
    cin >> m >> d >> r;
    int w = power(3, (P - 1) / d);
    fill(v, v + d, 1);
    for (int i = 1; i <= m; ++i)
    {
        long long n, a;
        cin >> n >> a;
        int u = power(w, a % d), t = 1;
        for (int j = 0; j < d; ++j)
        {
            v[j] = 1LL * v[j] * power((1 + t) % P, n) % P;
            t = 1LL * t * u % P;
        }
    }
    int u = power(w, d - r), t = 1, ans = 0;
    for (int j = 0; j < d; ++j)
    {
        ans = (ans + 1LL * t * v[j]) % P;
        t = 1LL * t * u % P;
    }
    cout << 1LL * ans * power(d, P - 2) % P << '\n';
}
