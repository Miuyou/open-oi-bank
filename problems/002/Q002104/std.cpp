#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n;
        long long x;
        cin >> n >> x;
        long long ans = -1;
        int cnt = 0;
        for (int i = 0; i + 1 < n; ++i)
        {
            if (((x >> i) & 3) == 1)
            {
                ans = (x >> (i + 2)) << (i + 2);
                ans |= 1LL << (i + 1);
                ans |= (1LL << cnt) - 1;
                break;
            }
            cnt += (x >> i) & 1;
        }
        cout << ans << "\n";
    }
}
