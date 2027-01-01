#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Record
{
    int score, t, id;
    bool operator<(const Record &x) const
    {
        if (score != x.score)
            return score > x.score;
        if (t != x.t)
            return t < x.t;
        return id < x.id;
    }
} a[N], b[N], l[N], r[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, t;
        cin >> x >> y >> t;
        a[i] = l[i] = {x, t, i};
        b[i] = r[i] = {y, t, i};
    }
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int best = lower_bound(a + 1, a + n + 1, r[i]) - a;
        int worst = lower_bound(b + 1, b + n + 1, l[i]) - b;
        if (r[i] < l[i])
            --worst;
        cout << best << " " << worst << "\n";
    }
}
