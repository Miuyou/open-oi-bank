#include <bits/stdc++.h>
using namespace std;
double ans[200005];
int main()
{
    int n;
    cin >> n;
    ans[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        ans[i] = ans[0] * p / 100;
        ans[0] *= (100 - p) / 100.0;
    }
    for (int i = 0; i <= n; ++i)
        printf("%.12f%c", ans[i], i == n ? '\n' : ' ');
}
