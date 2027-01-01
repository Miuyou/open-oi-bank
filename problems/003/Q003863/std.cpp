#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, u, a, b, t;
    string s;
    cin >> n >> u >> a >> b >> t >> s;
    long double p = u / 100.0L;
    for (int i = 0; i < n; ++i)
    {
        if (i)
            p = (p * (100 - t) + (1 - p) * t) / 100;
        long double x = p * (s[i] == '1' ? a : 100 - a);
        long double y = (1 - p) * (s[i] == '1' ? b : 100 - b);
        p = x / (x + y);
    }
    printf("%.15Lf\n", p);
}
