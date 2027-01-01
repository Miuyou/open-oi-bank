#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    long long ans = 0;
    bool ok = false;
    cin >> n >> k;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        if (x >= k)
            ok = true;
        ans += min(x, k - 1);
    }
    cout << (ok ? ans + 1 : -1);
}
