#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long g, a, b;
    cin >> n >> g >> a >> b;
    while (n--)
    {
        long long d;
        cin >> d;
        b += d;
        a += b;
        g += a;
        cout << d + g << ' ' << b << ' ' << a << ' ' << g << '\n';
    }
}
