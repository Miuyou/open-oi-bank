#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    long long c;
    cin >> n >> c >> m;
    long long f = 1 % m, g = 0;
    for (int i = 1; i <= n; ++i)
    {
        g = ((i - 1 + c) * g + c * f) % m;
        f = (i - 1 + c) * f % m;
    }
    cout << f << " " << g << "\n";
}
