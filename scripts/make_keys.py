"""Identity keys of des_split: one key pair per node.

    python3 scripts/make_keys.py [--curve 256] [--nodes 17] [DIR]

Writes DIR/id_node0 .. DIR/id_node<N-1>, each node's private key (hex), and
DIR/pubs, every node's public key (x || y, uncompressed, hex), one line per
node, then "auditor" and the auditor's, whose private key is DIR/auditor (given
to des_audit only, never to a node), on the curve of DES_CURVE (256 by default); DIR is secrets/ by default.
compose.yaml gives each container its own private key and the public keys as
Docker secrets, so no image holds a private key. Run it again when the curve
changes. No dependencies: the curve arithmetic is below, checked at every run.
"""
import argparse
import os
import secrets

CURVES = {  # NIST P-192, P-224, P-256 (FIPS 186-4, D.1.2): p, b, Gx, Gy, n; a = -3
    192: (0xfffffffffffffffffffffffffffffffeffffffffffffffff,
          0x64210519e59c80e70fa7e9ab72243049feb8deecc146b9b1,
          0x188da80eb03090f67cbf20eb43a18800f4ff0afd82ff1012,
          0x07192b95ffc8da78631011ed6b24cdd573f977a11e794811,
          0xffffffffffffffffffffffff99def836146bc9b1b4d22831),
    224: (0xffffffffffffffffffffffffffffffff000000000000000000000001,
          0xb4050a850c04b3abf54132565044b0b7d7bfd8ba270b39432355ffb4,
          0xb70e0cbd6bb4bf7f321390b94a03c1d356c21122343280d6115c1d21,
          0xbd376388b5f723fb4c22dfe6cd4375a05a07476444d5819985007e34,
          0xffffffffffffffffffffffffffff16a2e0b8f03e13dd29455c5c2a3d),
    256: (0xffffffff00000001000000000000000000000000ffffffffffffffffffffffff,
          0x5ac635d8aa3a93e7b3ebbd55769886bc651d06b0cc53b0f63bce3c3e27d2604b,
          0x6b17d1f2e12c4247f8bce6e563a440f277037d812deb33a0f4a13945d898c296,
          0x4fe342e2fe1a7f9b8ee7eb4a7c0f9e162bce33576b315ececbb6406837bf51f5,
          0xffffffff00000000ffffffffffffffffbce6faada7179e84f3b9cac2fc632551),
}


def curve(bits):
    p, b, gx, gy, n = CURVES[bits]

    def add(P, Q):                      # affine; None is the point at infinity
        if P is None:
            return Q
        if Q is None:
            return P
        if P[0] == Q[0] and (P[1] + Q[1]) % p == 0:
            return None
        if P == Q:
            lam = (3 * P[0] * P[0] - 3) * pow(2 * P[1], -1, p) % p
        else:
            lam = (Q[1] - P[1]) * pow(Q[0] - P[0], -1, p) % p
        x = (lam * lam - P[0] - Q[0]) % p
        return x, (lam * (P[0] - x) - P[1]) % p

    def mul(k, P):
        R = None
        while k:
            if k & 1:
                R = add(R, P)
            P, k = add(P, P), k >> 1
        return R

    def on_curve(P):
        return (P[1] * P[1] - (P[0] ** 3 - 3 * P[0] + b)) % p == 0

    G = (gx, gy)
    assert on_curve(G) and mul(n, G) is None, "curve constants"
    return n, G, mul, on_curve


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('dir', nargs='?', default='secrets')
    ap.add_argument('--curve', type=int, default=256, choices=sorted(CURVES))
    ap.add_argument('--nodes', type=int, default=17, help='the plant and the supervisor nodes (default 17)')
    a = ap.parse_args()
    n, G, mul, on_curve = curve(a.curve)
    size = a.curve // 8
    os.makedirs(a.dir, exist_ok=True)
    os.chmod(a.dir, 0o700)               # the files are readable (see below): the directory is not
    pubs = [f'# identity keys of des_split, NIST P-{a.curve}: node 0 is the plant']
    for i in range(a.nodes):
        d = secrets.randbelow(n - 1) + 1
        Q = mul(d, G)
        assert on_curve(Q)
        path = os.path.join(a.dir, f'id_node{i}')
        with open(path, 'w') as f:
            f.write(f'{d:0{2 * size}x}\n')
        os.chmod(path, 0o644)            # read by the container's unprivileged user
        pubs.append(f'{Q[0]:0{2 * size}x}{Q[1]:0{2 * size}x}')
    d = secrets.randbelow(n - 1) + 1     # the auditor's: no container of the run gets it
    Q = mul(d, G)
    with open(os.path.join(a.dir, 'auditor'), 'w') as f:
        f.write(f'{d:0{2 * size}x}\n')
    os.chmod(os.path.join(a.dir, 'auditor'), 0o644)
    pubs.append(f'auditor {Q[0]:0{2 * size}x}{Q[1]:0{2 * size}x}')
    with open(os.path.join(a.dir, 'pubs'), 'w') as f:
        f.write('\n'.join(pubs) + '\n')
    print(f'{a.nodes} identity keys on P-{a.curve} in {a.dir}/ (id_node0 .. id_node{a.nodes - 1}, pubs)')


if __name__ == '__main__':
    main()
