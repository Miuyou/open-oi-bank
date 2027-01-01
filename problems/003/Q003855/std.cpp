#include <bits/stdc++.h>
using namespace std;
int a[200005];
int main()
{
    int n, k;
    cin >> n >> k;
    long double avg = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        avg += a[i];
    }
    avg /= n;
    for (int i = 1; i <= n; ++i)
        v += (a[i] - avg) * (a[i] - avg);
    v = v / n * k;
    printf("%.15Lf %.15Lf\n", v, n == 1 ? 0.0L : v * (n - k) / (n - 1));
}
