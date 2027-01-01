#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, last = -1, ans = 4;
    string order = "VTIL";
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        int x = order.find(c);
        if (x < last)
        {
            cout << -1;
            return 0;
        }
        if (x != last)
            --ans;
        last = x;
    }
    cout << ans;
}
