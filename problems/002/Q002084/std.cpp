#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x;
    int b, w;
    cin >> x >> b >> w;
    string t = "0123456789ABCDEF", ans(w, '0');
    for (int i = w - 1; i >= 0; --i)
    {
        ans[i] = t[x % b];
        x /= b;
    }
    if (x)
        cout << "FULL";
    else
        cout << ans;
}
