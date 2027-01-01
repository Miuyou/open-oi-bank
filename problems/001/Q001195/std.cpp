#include <bits/stdc++.h>
using namespace std;
struct Locker
{
    int building, floor, id;
};
int main()
{
    int n, a, b, c, cnt = 0;
    cin >> n >> a >> b >> c;
    Locker ans{};
    for (int i = 1; i <= n; ++i)
    {
        Locker p;
        cin >> p.building >> p.floor >> p.id;
        if ((a == 0 || a == p.building) && (b == 0 || b == p.floor) && c == p.id)
        {
            ++cnt;
            ans = p;
        }
    }
    if (cnt == 0)
        cout << "NONE";
    else if (cnt > 1)
        cout << "MANY " << cnt;
    else
        cout << ans.building << ' ' << ans.floor << ' ' << ans.id;
}
