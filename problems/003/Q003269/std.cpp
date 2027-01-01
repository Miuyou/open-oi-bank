#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
long long f[N];
int main()
{
    int n, sum = 0;
    long long b;
    cin >> n >> b;
    fill(f + 1, f + N, inf);
    for (int i = 1; i <= n; ++i)
    {
        int v, p;
        long long c;
        cin >> v >> c >> p;
        for (int j = sum; j >= 0; --j)
        {
            if (f[j] != inf)
                f[j + v] = min(f[j + v], f[j] * p / 100 + c);
        }
        sum += v;
    }
    while (f[sum] > b)
        --sum;
    cout << sum;
}
