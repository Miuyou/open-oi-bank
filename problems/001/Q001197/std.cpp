#include <bits/stdc++.h>
using namespace std;
struct Card
{
    int id, h, t;
};

bool better(Card a, Card b)
{
    long long x = 1LL * a.h * b.t, y = 1LL * b.h * a.t;
    if (x != y)
        return x > y;
    if (a.t != b.t)
        return a.t > b.t;
    return a.id < b.id;
}
int main()
{
    int n, k;
    cin >> n >> k;
    Card ans{};
    for (int i = 1; i <= n; ++i)
    {
        Card a;
        cin >> a.id >> a.h >> a.t;
        if (a.t >= k && (!ans.id || better(a, ans)))
            ans = a;
    }
    if (ans.id)
        cout << ans.id << ' ' << ans.h << ' ' << ans.t;
    else
        cout << "NONE";
}
