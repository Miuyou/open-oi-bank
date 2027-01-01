#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long x;
        cin >> x;
        string ans;
        while (x)
        {
            if (x % 2 == 0)
                ans += '.';
            else if (x % 4 == 1)
            {
                ans += 'R';
                --x;
            }
            else
            {
                ans += 'L';
                ++x;
            }
            x /= 2;
        }
        reverse(ans.begin(), ans.end());
        cout << ans << "\n";
    }
}
