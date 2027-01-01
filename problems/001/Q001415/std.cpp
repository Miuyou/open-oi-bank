#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, cnt = 0, ans = 0;
    cin >> p;
    for (int a = 1; 3 * a <= p; ++a)
        for (int b = a; a + 2 * b <= p; ++b)
        {
            int c = p - a - b;
            if (a + b <= c)
                continue;
            cnt++;
            if (a < b && b < c)
                ans++;
        }
    cout << cnt << " " << ans;
}
