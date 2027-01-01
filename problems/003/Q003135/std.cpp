#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long a = 1 % m, b = 0;
    for (int i = 2; i <= n; ++i)
    {
        long long c = (i - 1) * (a + b) % m;
        a = b;
        b = c;
    }
    cout << (n ? b : a);
}
