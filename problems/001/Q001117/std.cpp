#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, p, t, s;
    cin >> n >> p >> t >> s;
    int ans = n * p;
    if (ans < t)
        ans += s;
    cout << ans;
}
