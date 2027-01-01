#include <bits/stdc++.h>
using namespace std;
using digits = vector<int>;
int k;
digits mul(const digits &a, const digits &b)
{
    digits c(k);
    for (int i = 0; i < k; ++i)
        for (int j = 0; i + j < k; ++j)
            c[i + j] += a[i] * b[j];
    for (int i = 0; i < k; ++i)
    {
        if (i + 1 < k)
            c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    return c;
}
int main()
{
    int a;
    long long e;
    cin >> a >> e >> k;
    digits x(k), ans(k);
    ans[0] = 1;
    for (int i = 0; i < k; ++i)
        x[i] = a % 10, a /= 10;
    for (; e; e >>= 1)
    {
        if (e & 1)
            ans = mul(ans, x);
        x = mul(x, x);
    }
    for (int i = k - 1; i >= 0; --i)
        cout << ans[i];
}
