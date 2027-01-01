#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k;
    cin >> n >> k;
    long long s = 0, t = 0;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        s += x;
        t += (x + k - 1) / k;
    }
    cout << (s + k - 1) / k << " " << t;
}
