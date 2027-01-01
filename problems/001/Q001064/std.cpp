#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, d;
    long long x;
    cin >> n >> x >> d;
    for (int i = 1; i <= n; ++i)
    {
        cout << x << '\n';
        x += d;
    }
    cout << "NEXT " << x << '\n';
}
