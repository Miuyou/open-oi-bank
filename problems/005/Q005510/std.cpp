#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k = 0;
    long long s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s += x;
        k += x >= 2;
    }
    if (s < 2LL * (n - 1))
        puts("-1");
    else
        cout << min(n, k + 2) - 1;
}
