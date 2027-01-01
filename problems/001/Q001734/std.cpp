#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 400000 + 10;
const int P = 998244353;
ll v[N], c[N];
int l[N], r[N], st[N];
int main()
{
    string s;
    int x, top = 0;
    cin >> s >> x;
    int n = s.size();
    for (int i = 0; i < n; ++i)
    {
        if (isdigit(s[i]))
            v[i] = s[i] - '0';
        else
        {
            int b = st[top--], a = st[top--];
            l[i] = a;
            r[i] = b;
            if (s[i] == '+')
                v[i] = (v[a] + v[b]) % P;
            if (s[i] == '-')
                v[i] = (v[a] - v[b] + P) % P;
            if (s[i] == '*')
                v[i] = v[a] * v[b] % P;
        }
        st[++top] = i;
    }
    c[n - 1] = 1;
    for (int i = n - 1; i >= 0; --i)
    {
        if (isdigit(s[i]))
            continue;
        int a = l[i], b = r[i];
        if (s[i] == '*')
        {
            c[a] = c[i] * v[b] % P;
            c[b] = c[i] * v[a] % P;
        }
        else
        {
            c[a] = c[i];
            c[b] = s[i] == '+' ? c[i] : (P - c[i]) % P;
        }
    }
    bool first = true;
    for (int i = 0; i < n; ++i)
    {
        if (!isdigit(s[i]))
            continue;
        if (!first)
            cout << " ";
        first = false;
        ll ans = (v[n - 1] + c[i] * (x - v[i])) % P;
        cout << (ans + P) % P;
    }
    cout << "\n";
}
