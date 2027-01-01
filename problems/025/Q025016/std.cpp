#include <bits/stdc++.h>
using namespace std;
class Pages
{
    int len;
    vector<int> id, cnt, best;

public:
    Pages(int n, int l) : len(l), id(n + 1, 1), cnt(2), best(2)
    {
        cnt[1] = n;
    }
    void share(int x, int y)
    {
        if (id[x] == id[y])
            return;
        --cnt[id[x]];
        id[x] = id[y];
        ++cnt[id[x]];
    }
    long long edit(const vector<pair<int, int>> &a)
    {
        long long ans = 0;
        vector<int> used;
        for (auto [x, d] : a)
        {
            int u = id[x];
            used.push_back(u);
            ans += len - d;
            best[u] = max(best[u], len - d);
            if (--cnt[u] == 0)
                ans -= best[u];
            id[x] = cnt.size();
            cnt.push_back(1);
            best.push_back(0);
        }
        for (int u : used)
            best[u] = 0;
        return ans;
    }
};

int main()
{
    int n, l, q;
    cin >> n >> l >> q;
    Pages p(n, l);
    while (q--)
    {
        int op, x;
        cin >> op >> x;
        if (op == 1)
        {
            int y;
            cin >> y;
            p.share(x, y);
        }
        else
        {
            vector<pair<int, int>> a(x);
            for (auto &[u, d] : a)
                cin >> u >> d;
            cout << p.edit(a) << '\n';
        }
    }
}
