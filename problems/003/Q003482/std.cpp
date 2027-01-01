#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    long double sum = 0, ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        int c;
        cin >> c;
        ans = c + 2 * sum / (i - 1);
        sum += ans;
    }
    printf("%.12Lf\n", ans);
}
