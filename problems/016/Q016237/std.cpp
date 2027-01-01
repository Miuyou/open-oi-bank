#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
using point = pair<long long, long long>;
point p[N];
map<point, int> cnt;
int main()
{
    int q, top = 0;
    cin >> q;
    cnt[p[0]] = 1;
    long long ans = 0;
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int x, y;
            cin >> x >> y;
            point v = {p[top].first + x, p[top].second + y};
            ans += cnt[v];
            p[++top] = v;
            ++cnt[v];
        }
        else if (top)
        {
            point v = p[top--];
            --cnt[v];
            ans -= cnt[v];
        }
        cout << ans << "\n";
    }
}
