#include <bits/stdc++.h>
using namespace std;
const int M = 65536;
const int W = M / 64;
char s[M + 2], t[M + 2];
int b[M + 1], d[M + 1], nxt[M + 1], ans[M + 1];
uint64_t eq[26][W], pos[W], neg[W];

int main()
{
    cin >> (s + 1) >> (t + 1);
    int m = strlen(s + 1), n = strlen(t + 1), w = (m + 63) / 64;
    for (int i = 0; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= m; ++i)
        eq[s[i] - 'a'][(i - 1) / 64] |= 1ULL << ((i - 1) % 64);
    fill(pos, pos + w, ~0ULL);
    uint64_t last = 1ULL << ((m - 1) % 64);
    d[0] = m;
    for (int j = 1; j <= n; ++j)
    {
        d[j] = d[j - 1];
        uint64_t carry = 0, shift = 1;
        for (int k = 0; k < w; ++k)
        {
            uint64_t p = pos[k], q = neg[k], e = eq[t[j] - 'a'][k];
            uint64_t x = p & e, u = p + x + carry;
            carry = u < p || (u == p && carry);
            uint64_t c = u ^ p ^ x;
            uint64_t down = p & (e | c), up = q | ~(p | e | c);
            if (k == w - 1)
            {
                if (down & last)
                    --d[j];
                if (up & last)
                    ++d[j];
            }
            uint64_t l = (up << 1) | shift;
            shift = up >> 63;
            neg[k] = l & (e | q);
            pos[k] = c | ~(l | e | q);
        }
    }
    fill(nxt, nxt + max(m, n) + 1, -1);
    for (int i = n; i >= 0; --i)
    {
        nxt[d[i]] = i;
        ans[i] = d[i] <= b[i] ? i : nxt[b[i]];
    }
    for (int i = 0; i <= n; ++i)
    {
        int j = ans[i];
        if (j < 0)
            puts("-1 -1");
        else
            printf("%d %d\n", j, d[j]);
    }
}
