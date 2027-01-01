#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, d, worst = 0;
    long long b, sum = 0;
    cin >> n >> b >> d;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        worst = max(worst, x);
        sum += x;
    }
    cout << (sum <= b) << ' ' << (worst <= d);
}
