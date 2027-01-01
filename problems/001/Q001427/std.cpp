#include <bits/stdc++.h>
using namespace std;
int days(int y, int m)
{
    int d[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)))
        return 29;
    return d[m];
}
int main()
{
    int s, a[3];
    cin >> s >> a[0] >> a[1] >> a[2];
    sort(a, a + 3);
    set<int> ans;
    do
    {
        int y = s / 100 * 100 + a[0], m = a[1], d = a[2];
        if (y < s)
            y += 100;
        if (m < 1 || m > 12 || d < 1 || d > days(y, m))
            continue;
        ans.insert(y * 10000 + m * 100 + d);
    } while (next_permutation(a, a + 3));
    cout << ans.size() << "\n";
    for (int x : ans)
        cout << x << "\n";
}
