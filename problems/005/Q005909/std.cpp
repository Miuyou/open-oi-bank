#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<long long> a(n), b;
    for (auto &x : a)
        cin >> x;
    sort(a.begin(), a.end());
    long long x = a[0] * a[n - 1];
    for (long long d = 2; d * d <= x; ++d)
        if (x % d == 0)
        {
            b.push_back(d);
            if (d * d != x)
                b.push_back(x / d);
        }
    sort(b.begin(), b.end());
    cout << (a == b ? x : -1);
}
