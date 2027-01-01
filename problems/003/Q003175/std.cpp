#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[5010];
int main()
{
    int n, l;
    cin >> n >> l;
    fill(f + 1, f + l + 1, inf);
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        sum += b;
        for (int j = l; j >= 1; --j)
            f[j] = min(f[j], f[max(0, j - a)] + b);
    }
    cout << (f[l] ? sum - f[l] + 1 : -1) << "\n";
}
