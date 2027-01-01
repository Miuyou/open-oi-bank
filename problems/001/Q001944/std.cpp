#include <bits/stdc++.h>
using namespace std;
struct Record
{
    int e, id;
};
map<int, Record> best;
bool mark[5010];
void add(int p, int e, int id)
{
    Record &r = best[p];
    if (e > r.e)
        r = {e, id};
    else if (e == r.e)
        r.id = 0;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int p = 2; p <= x / p; ++p)
        {
            if (x % p)
                continue;
            int e = 0;
            while (x % p == 0)
            {
                ++e;
                x /= p;
            }
            add(p, e, i);
        }
        if (x > 1)
            add(x, 1, i);
    }
    for (auto t : best)
        if (t.second.id)
            mark[t.second.id] = true;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        cnt += mark[i];
    cout << cnt;
    for (int i = 1; i <= n; ++i)
        if (mark[i])
            cout << ' ' << i;
}
