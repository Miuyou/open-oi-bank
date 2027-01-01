#include <bits/stdc++.h>
using namespace std;
int a[3];
bool check(int m, int x, int y)
{
    for (int i = 0; i < 3; ++i)
        if (2 * a[i] + (i == x) + (i == y) > m + 1)
            return false;
    return true;
}
int main()
{
    cin >> a[0] >> a[1] >> a[2];
    char x;
    cin >> x;
    int n = a[0] + a[1] + a[2], first = x - 'A', last = first;
    --a[first];
    string ans(1, x);
    for (int m = n - 2; m >= 0; --m)
    {
        int chosen = -1;
        for (int i = 0; i < 3; ++i)
        {
            if (i == last || !a[i])
                continue;
            --a[i];
            if (check(m, i, first))
            {
                chosen = i;
                break;
            }
            ++a[i];
        }
        if (chosen == -1)
        {
            cout << "-1\n";
            return 0;
        }
        last = chosen;
        ans += 'A' + chosen;
    }
    cout << ans << "\n";
}
