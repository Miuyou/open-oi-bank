#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], c[N];
long long f[N];
int main()
{
    int n;
    long long d, sum = 0;
    cin >> n >> d >> a[n + 1];
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> c[i];
        sum += c[i];
    }
    for (int i = 1; i <= n + 1; ++i)
    {
        f[i] = -1;
        for (int j = 0; j < i; ++j)
        {
            int v = a[i] - a[j];
            if (f[j] < 0 || v < i - j || v > d * (i - j))
                continue;
            f[i] = max(f[i], f[j] + c[i]);
        }
    }
    cout << (f[n + 1] < 0 ? -1 : sum - f[n + 1]);
}
