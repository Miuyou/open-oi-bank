#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
ll a[N], b[N];
int main()
{
    int n, p = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        a[i] += a[i - 1];
        b[i] += b[i - 1];
        while (a[p] < b[i] - b[p])
            ++p;
        ll u = b[i] - b[p - 1], v = a[p];
        if (u <= v)
            cout << u << " " << p - 1 << "\n";
        else
            cout << v << " " << p << "\n";
    }
}
