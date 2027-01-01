#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, q;
    cin >> n >> q;
    int l = -1000000000, r = 1000000000;
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        l = min(b, max(l, a));
        r = min(b, max(r, a));
    }
    while (q--)
    {
        int x;
        cin >> x;
        cout << min(r, max(l, x)) << '\n';
    }
}
