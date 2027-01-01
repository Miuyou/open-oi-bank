#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
struct Plan
{
    long long score;
    int days;
    void take(Plan p, int v, int d)
    {
        p.score += v;
        p.days += d;
        if (p.score > score || (p.score == score && p.days < days))
            *this = p;
    }
};
int d[N], v[N];
Plan f[N][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> v[i];
    for (int i = n; i; --i)
    {
        for (int b = 0; b <= 1; ++b)
        {
            f[i][b] = f[i + 1][b];
            if (i + d[i] <= n + 1)
                f[i][b].take(f[i + d[i]][b], v[i], d[i]);
        }
        int s = (d[i] + 1) / 2;
        if (i + s <= n + 1)
            f[i][1].take(f[i + s][0], v[i], s);
    }
    cout << f[1][1].score << " " << f[1][1].days;
}
