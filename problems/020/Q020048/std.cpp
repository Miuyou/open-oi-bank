#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Batch
{
    int left;
    ll times, sum, low;
    void add(ll s, ll p)
    {
        low = min(low, sum + p);
        sum += s;
    }
};
int main()
{
    string line;
    Batch all = {0, 1, 0, 0};
    int cnt = 0;
    while (getline(cin, line))
    {
        istringstream in(line);
        vector<Batch> st;
        char op;
        while (in >> op)
        {
            if (op == 'B')
            {
                int k;
                ll t;
                if (!(in >> k >> t))
                    break;
                st.push_back({k, t, 0, 0});
                continue;
            }
            ll s;
            if (!(in >> s))
                break;
            ll p = min(0LL, s);
            while (true)
            {
                if (st.empty())
                {
                    all.add(s, p);
                    ++cnt;
                    break;
                }
                Batch &u = st.back();
                u.add(s, p);
                if (--u.left)
                    break;
                s = u.sum * u.times;
                p = u.low + min(0LL, u.sum * (u.times - 1));
                st.pop_back();
            }
        }
    }
    cout << cnt << " " << -all.low << " " << all.sum - all.low;
}
