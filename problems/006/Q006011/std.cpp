#include <bits/stdc++.h>
using namespace std;
long long r[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
        cin >> r[i];
    long long x = r[1] + 1;
    cout << x;
    for (int i = 1; i < n; ++i)
    {
        long long y = r[i];
        if (y <= r[i + 1])
            y += ((r[i + 1] - y) / x + 1) * x;
        x = y;
        cout << " " << x;
    }
}
