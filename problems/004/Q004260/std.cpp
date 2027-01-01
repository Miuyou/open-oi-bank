#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, p, c;
    cin >> n >> p >> c;
    long long ans = 1;
    for (int i = 0; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        if ((i + 1) % p == 0)
        {
            if (a)
                ans = 0;
            else
                ans = ans * p % 1000000007;
        }
    }
    cout << ans;
}
