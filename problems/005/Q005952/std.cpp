#include <bits/stdc++.h>
using namespace std;
int c[10000010];
int main()
{
    int n, ans = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        if (!c[i])
            for (int j = i; j <= n; j += i)
                ++c[j];
        if (c[i] == 2)
        {
            ++ans;
            sum += i;
        }
    }
    cout << ans << " " << sum;
}
