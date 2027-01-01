#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N];
long long f[N];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> a[i] >> c;
        sum += c;
        int j = i - 1;
        if (i > 1 && abs(a[i] - a[i - 1]) < d)
            --j;
        f[i] = max(f[i - 1], f[j] + c);
    }
    cout << sum - f[n];
}
