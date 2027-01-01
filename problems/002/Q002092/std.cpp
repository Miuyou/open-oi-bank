#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x;
    cin >> x;
    string ans;
    do
    {
        int d = (x % 3 + 3) % 3;
        if (d == 2)
            d = -1;
        ans += "L0R"[d + 1];
        x = (x - d) / 3;
    } while (x);
    reverse(ans.begin(), ans.end());
    cout << ans;
}
