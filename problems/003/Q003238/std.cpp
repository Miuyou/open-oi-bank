#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int p;
    string s;
    cin >> n >> p >> s;
    long double ans = max(0LL, n - (long long)s.size() + 1);
    for (char c : s)
        ans = ans * (c == 'A' ? p : 100 - p) / 100;
    printf("%.15Lf\n", ans);
}
