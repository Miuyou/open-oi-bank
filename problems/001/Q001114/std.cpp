#include <bits/stdc++.h>
using namespace std;
int a[200005];
int main()
{
    int n, k;
    cin >> n >> k;
    int m = -1000000000;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    double sum = 0;
    for (int i = 1; i <= n; ++i)
        sum += exp(a[i] - m);
    printf("%.12f\n", exp(a[k] - m) / sum);
}
