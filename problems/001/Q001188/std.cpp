#include <bits/stdc++.h>
using namespace std;
long long &lighter(long long &a, long long &b)
{
    if (a <= b)
        return a;
    return b;
}
int main()
{
    int n;
    long long a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        lighter(a, b) += x;
    }
    cout << a << ' ' << b;
}
