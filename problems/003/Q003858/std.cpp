#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    cin >> n >> m;
    long double e = (long double)m / n, v = e * (1 - e);
    if (n > 1)
        v += e * (m - 1) / (n - 1);
    printf("%.18Lf %.18Lf\n", e, v);
}
