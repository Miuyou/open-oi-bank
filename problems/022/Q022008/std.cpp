#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, b[N], pos[N], tr[N];
bool vis[N];
long long save[N];
void add(int x)
{
    for (; x <= n; x += x & -x)
        ++tr[x];
}
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += tr[x];
    return s;
}
int main()
{
    cin >> n;
    long long inv = 0, total = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        pos[b[i]] = i;
        inv += i - 1 - sum(b[i]);
        add(b[i]);
    }
    set<int> st;
    for (int i = 1; i < n; ++i)
    {
        int c;
        cin >> c;
        total += c;
        int p = pos[i], l = p == 1 ? n : p - 1, r = p == n ? 1 : p + 1;
        vis[p] = 1;
        if (!vis[l])
            st.insert(p);
        if (vis[r])
            st.erase(r);
        if (st.size() == 1)
            save[*st.begin()] += c;
    }
    long long ans = LLONG_MAX;
    int id = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long v = inv + total - save[i];
        if (v < ans)
        {
            ans = v;
            id = i;
        }
        inv += n + 1 - 2 * b[i];
    }
    cout << ans << " " << id;
}
