#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, ans = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            int j;
            cin >> j;
            ans = max(ans, i - j);
        }
    }
    cout << ans;
}
