#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, b, s, k;
    cin >> n >> b >> s >> k;
    long double ans = 0;
    for (int i = s; i < k; ++i)
        ans += (n + b) * 1.0L / (n - i);
    printf("%.12Lf\n", ans);
}
