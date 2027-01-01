#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100005, M = 150005, mod = 1000000007;
const ll inf = 1LL << 60;

int n, m, u[M], v[M], w[M], pre[2 * M], face[2 * M], cnt;
int from[N], pos[M];
vector<int> g[N], e[M];
using State = pair<ll, int>;
ll d[2 * M];
int ways[2 * M];

void dual()
{
    for (int x = 1; x <= n; ++x)
    {
        int k;
        cin >> k;
        int first = 0, last = 0;
        while (k--)
        {
            int i;
            cin >> i;
            g[x].push_back(i);
            int h = 2 * i + (v[i] == x);
            if (!first)
                first = h;
            pre[h] = last;
            last = h;
        }
        pre[first] = last;
    }
    for (int h = 2; h <= 2 * m + 1; ++h)
        if (!face[h])
        {
            ++cnt;
            int t = h;
            do
            {
                face[t] = cnt;
                t = pre[t ^ 1];
            } while (t != h);
        }
    for (int i = 1; i <= m; ++i)
    {
        e[face[2 * i]].push_back(2 * i + 1);
        e[face[2 * i + 1]].push_back(2 * i);
    }
}

vector<int> path()
{
    queue<int> q;
    q.push(1);
    from[1] = -1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : g[x])
        {
            int y = u[i] ^ v[i] ^ x;
            if (from[y])
                continue;
            from[y] = i;
            q.push(y);
        }
    }
    vector<int> p;
    for (int x = n; x != 1;)
    {
        int i = from[x];
        p.push_back(i);
        x = u[i] ^ v[i] ^ x;
    }
    reverse(p.begin(), p.end());
    for (int j = 0; j < (int)p.size(); ++j)
        pos[p[j]] = j + 1;
    return p;
}

pair<ll, int> calc(int id)
{
    int s = 2 * face[2 * id + 1], t = 2 * face[2 * id];
    fill(d, d + 2 * cnt + 2, inf);
    fill(ways, ways + 2 * cnt + 2, 0);
    priority_queue<State, vector<State>, greater<State>> q;
    d[s] = 0;
    ways[s] = 1;
    q.push({0, s});
    while (!q.empty())
    {
        auto [len, x] = q.top();
        q.pop();
        if (d[x] != len)
            continue;
        if (x == t)
            break;
        for (int h : e[x / 2])
        {
            int i = h / 2;
            if (pos[i] && pos[i] <= pos[id])
                continue;
            int y = 2 * face[h] + ((x & 1) ^ (pos[i] != 0));
            ll z = len + w[i];
            if (z < d[y])
            {
                d[y] = z;
                ways[y] = ways[x];
                q.push({z, y});
            }
            else if (z == d[y])
            {
                ways[y] = (ways[y] + ways[x]) % mod;
            }
        }
    }
    return {d[t] + w[id], ways[t]};
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> u[i] >> v[i] >> w[i];
    dual();
    ll ans = inf;
    int num = 0;
    for (int i : path())
    {
        auto [cost, z] = calc(i);
        if (cost < ans)
        {
            ans = cost;
            num = z;
        }
        else if (cost == ans)
        {
            num = (num + z) % mod;
        }
    }
    cout << ans << " " << num << "\n";
    return 0;
}
