#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    if (1LL * n * (n - 1) / 2 < k)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long cap = 1LL * (n - i) * (n - i - 1) / 2;
        if (k <= cap)
            cout << i << (i == n ? '\n' : ' ');
        else
        {
            int x = i + k - cap;
            cout << x;
            for (int j = n; j >= i; --j)
                if (j != x)
                    cout << " " << j;
            break;
        }
    }
}
