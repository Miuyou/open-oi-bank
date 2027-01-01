#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, len = 0;
    long long ans = 0;
    cin >> n >> m;
    while (n--)
    {
        int a;
        scanf("%d", &a);
        if (gcd(a, m) == 1)
            ++len;
        else
            len = 0;
        ans += len;
    }
    cout << ans;
}
