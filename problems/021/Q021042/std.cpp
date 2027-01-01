#include <bits/stdc++.h>
using namespace std;
const int N = 6010, D = 200000;
int n, a[N], c[2 * D + 1];
long long calc(int k)
{
    long long s = 0;
    for (int l = k + 1; l <= n; ++l)
        s += c[a[l] - a[k] + D];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long cross = 0, touch = 0;
    for (int k = 1; k <= n; ++k)
    {
        long long x = calc(k);
        for (int i = 1; i < k; ++i)
            ++c[a[i] - a[k] + D];
        long long y = calc(k);
        cross += x;
        touch += y - x;
    }
    cout << cross << " " << touch;
}
