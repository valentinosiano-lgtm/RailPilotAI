"""Generate seasonal meshes with the vanilla tent light appearance."""

import argparse
from itertools import pairwise
import math
from pathlib import Path
import random
import struct


VANILLA_DATA = r'dz\gear\camping\data'
LIGHT_COLORS = ('red', 'yellow', 'green', 'blue')
DEFAULT_UV = ((0, 0), (0, 1), (1, 1), (1, 0))
BULB_UV = ((0.638, 0.367), (0.012, 0.367), (0.012, 0.004), (0.638, 0.004))


def tag(name, payload):
    return b'\x01' + name.encode('ascii') + b'\0' + struct.pack('<I', len(payload)) + payload


AUTOCENTER_OFF = tag('#Property#', b'autocenter\0'.ljust(64, b'\0') + b'0\0'.ljust(64, b'\0'))


def unmeshed_lod(resolution, points, tags):
    header = b'P3DM' + struct.pack('<6I', 28, 256, len(points), 0, 0, 0)
    vertices = b''.join(struct.pack('<3fI', *point, 0) for point in points)
    return header + vertices + b'TAGG' + tags + tag('#EndOfFile#', b'') + struct.pack('<f', resolution)


def color_texture(color):
    rgb = ','.join(str(channel) for channel in color)
    return f'#(argb,8,8,3)color({rgb},1,CO)'


def slack_path(corners, max_sag, rng):
    """Interpolate between fixed supports, keeping every corner on its edge."""
    path = [corners[0]]
    for begin, end in pairwise(corners):
        length = math.dist(begin, end)
        spans = max(1, round(length / 1.05))
        anchors = [begin]
        for index in range(1, spans):
            ratio = (index + rng.uniform(-0.15, 0.15)) / spans
            anchors.append(tuple(a + (b - a) * ratio for a, b in zip(begin, end)))
        anchors.append(end)
        vertical = abs(end[1] - begin[1]) > length * 0.8
        axis = 2 if vertical else 1
        for start, finish in pairwise(anchors):
            # Gravity gives horizontal runs a slight sag. The shorter
            # vertical clips leave only a little side-to-side slack.
            depth = rng.uniform(0.55, 1.0) * max_sag * min(1.0, math.dist(start, finish))
            if vertical:
                depth *= rng.choice((-0.45, 0.45))
            for sample in range(1, 5):
                ratio = sample / 4
                point = [a + (b - a) * ratio for a, b in zip(start, finish)]
                point[axis] -= 4 * depth * ratio * (1 - ratio)
                path.append(tuple(point))
    return path


class Mesh:
    def __init__(self):
        self.points = []
        self.faces = []

    def box(self, low, high, texture):
        start = len(self.points)
        self.points.extend((x, y, z) for z in (low[2], high[2])
                           for y in (low[1], high[1]) for x in (low[0], high[0]))
        for face in ((0, 2, 3, 1), (4, 5, 7, 6), (0, 1, 5, 4),
                     (2, 6, 7, 3), (0, 4, 6, 2), (1, 3, 7, 5)):
            self.faces.append((tuple(start + index for index in face), texture, '', DEFAULT_UV))

    def ellipsoid(self, center, radii, color, meridians=12, bands=7):
        texture = color_texture(color)
        start = len(self.points)
        x, y, z = center
        rx, ry, rz = radii
        self.points.append((x, y - ry, z))
        for band in range(1, bands):
            latitude = math.pi * band / bands
            for step in range(meridians):
                angle = math.tau * step / meridians
                self.points.append((x + rx * math.sin(latitude) * math.cos(angle),
                                    y - ry * math.cos(latitude),
                                    z + rz * math.sin(latitude) * math.sin(angle)))
        top = len(self.points)
        self.points.append((x, y + ry, z))

        for step in range(meridians):
            next_step = (step + 1) % meridians
            self.faces.append(((start, start + 1 + step, start + 1 + next_step), texture, '', DEFAULT_UV))
            for ring in range(bands - 2):
                a = start + 1 + ring * meridians + step
                b = start + 1 + ring * meridians + next_step
                self.faces.append(((a, a + meridians, b + meridians, b), texture, '', DEFAULT_UV))
            self.faces.append(((top, top - meridians + next_step, top - meridians + step), texture, '', DEFAULT_UV))

    def bulb(self, center, color, tilt):
        # MediumTent uses two crossed cards per bulb, with a region of the
        # vanilla alpha texture and the matching energized vanilla material.
        texture = VANILLA_DATA + r'\christmas_lights_string_ca.paa'
        material = VANILLA_DATA + f'\\christmas_lights_{color}_on.rvmat'
        x, y, z = center
        half_width = 0.011
        top, bottom = y + 0.028, y - 0.028
        tilt_x, tilt_z = tilt
        for dx, dz in ((half_width, 0), (0, half_width)):
            first = len(self.points)
            self.points.extend(((x + tilt_x - dx, top, z + tilt_z - dz),
                                (x + tilt_x + dx, top, z + tilt_z + dz),
                                (x - tilt_x + dx, bottom, z - tilt_z + dz),
                                (x - tilt_x - dx, bottom, z - tilt_z - dz)))
            indices = tuple(range(first, first + 4))
            self.faces.append((indices, texture, material, BULB_UV))
            self.faces.append((indices[::-1], texture, material, BULB_UV[::-1]))

    def cable(self, path, surface_normal):
        wire_texture = VANILLA_DATA + r'\christmas_lights_stringe_co.paa'
        sides = 6
        start = len(self.points)
        for index, point in enumerate(path):
            previous = path[index - 1] if index else path[-2]
            following = path[index + 1] if index + 1 < len(path) else path[1]
            x, y, z = (after - before for before, after in zip(previous, following))
            nx, ny, nz = surface_normal
            cross = (y * nz - z * ny, z * nx - x * nz, x * ny - y * nx)
            length = math.hypot(*cross)
            for side in range(sides):
                angle = math.tau * side / sides
                radial = (math.cos(angle), math.sin(angle) / length)
                self.points.append(tuple(offset + 0.006 * (normal * radial[0] + lateral * radial[1])
                                         for offset, normal, lateral in zip(point, surface_normal, cross)))
        for index in range(len(path) - 1):
            ring = start + sides * index
            for side in range(sides):
                a = ring + side
                b = ring + (side + 1) % sides
                self.faces.append(((a, b, b + sides, a + sides), wire_texture, '', DEFAULT_UV))

    def wire(self, corners, surface_normal, max_sag, seed):
        rng = random.Random(seed)
        path = slack_path(corners, max_sag, rng)
        self.cable(path, surface_normal)
        distance_to_bulb = rng.uniform(0.05, 0.11)
        for begin, end in pairwise(path):
            length = math.dist(begin, end)
            while distance_to_bulb < length:
                ratio = distance_to_bulb / length
                center = tuple(a + (b - a) * ratio for a, b in zip(begin, end))
                tilt = rng.uniform(-0.011, 0.011), rng.uniform(-0.015, 0.015)
                self.bulb(center, rng.choice(LIGHT_COLORS), tilt)
                distance_to_bulb += rng.triangular(0.168, 0.245, 0.180)
            distance_to_bulb -= length

    def write(self, path, illuminated=True):
        lod = bytearray(b'P3DM' + struct.pack('<6I', 28, 256, len(self.points), len(self.faces), len(self.faces), 0))
        lod.extend(b''.join(struct.pack('<3fI', *point, 0) for point in self.points))
        for indices, _, _, _ in self.faces:
            normal = self.normal(indices)
            lod.extend(struct.pack('<3f', *normal))
        for face_number, (indices, texture, material, coordinates) in enumerate(self.faces):
            lod.extend(struct.pack('<I', len(indices)))
            for vertex, (u, v) in zip(indices, coordinates):
                lod.extend(struct.pack('<II2f', vertex, face_number, u, 1 - v))
            lod.extend(bytes(16 * (4 - len(indices)) + 4))
            if not illuminated:
                material = ''
            lod.extend(f'{texture}\0{material}\0'.encode('ascii'))
        lod.extend(b'TAGG')
        lod.extend(AUTOCENTER_OFF)
        lod.extend(tag('#EndOfFile#', b''))
        lod.extend(struct.pack('<f', 1.0))
        # The engine takes the origin property from Geometry. Keep that LOD
        # empty so the ornament never obstructs boarding, and expose its
        # authoring origin as a memory point for the native attachment audit.
        geometry = unmeshed_lod(1e13, (), AUTOCENTER_OFF)
        memory = unmeshed_lod(1e15, ((0, 0, 0),), tag('rp_christmas_anchor', b'\x01'))
        path.write_bytes(b'MLOD' + struct.pack('<II', 257, 3) + lod + geometry + memory)

    def normal(self, indices):
        a, b, c = (self.points[index] for index in indices[:3])
        u = tuple(y - x for x, y in zip(a, b))
        v = tuple(y - x for x, y in zip(a, c))
        cross = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
        length = math.hypot(*cross)
        return tuple(component / length for component in cross)


def closed_wagon(folder):
    # Train_Wagon_Box has two side openings. The wire climbs each jamb and
    # crosses its lintel without running across the threshold.
    mesh = Mesh()
    for side, x in enumerate((-1.173, 1.174)):
        mesh.wire([(x, y, z) for y, z in (
            (-0.48, -5.43), (1.89, -5.43), (1.89, 5.43), (-0.48, 5.43),
            (-0.48, 1.25), (1.81, 1.25), (1.81, -1.25), (-0.48, -1.25), (-0.48, -5.43)
        )], (1, 0, 0), max_sag=0.052, seed=742 + side)
    mesh.write(folder / 'box_lights.p3d')
    mesh.write(folder / 'box_lights_off.p3d', illuminated=False)


def flat_wagon(folder):
    mesh = Mesh()
    mesh.wire([(x, 0.79, z) for x, z in (
        (-1.11, -8.23), (-1.11, 8.23), (1.17, 8.23), (1.17, -8.23), (-1.11, -8.23)
    )], (0, 1, 0), max_sag=0.033, seed=713)
    mesh.write(folder / 'flat_lights.p3d')
    mesh.write(folder / 'flat_lights_off.p3d', illuminated=False)


def snowman(folder):
    mesh = Mesh()
    snow = (0.92, 0.945, 0.95)
    coal = (0.038, 0.039, 0.048)
    red = (0.68, 0.045, 0.037)
    mesh.ellipsoid((0, 0.255, 0), (0.32, 0.255, 0.27), snow)
    mesh.ellipsoid((0, 0.565, 0), (0.24, 0.22, 0.20), snow)
    mesh.ellipsoid((0, 0.85, 0), (0.185, 0.195, 0.17), snow)
    mesh.ellipsoid((0, 0.707, 0), (0.22, 0.052, 0.185), red)
    mesh.box((0.07, 0.50, 0.141), (0.145, 0.718, 0.187), color_texture(red))
    mesh.ellipsoid((0, 1.006, -0.02), (0.23, 0.025, 0.207), coal)
    mesh.ellipsoid((0, 1.095, -0.02), (0.149, 0.104, 0.139), coal)
    mesh.ellipsoid((0, 1.039, -0.019), (0.153, 0.031, 0.145), red)
    for x in (-0.071, 0.071):
        mesh.ellipsoid((x, 0.895, 0.152), (0.024, 0.025, 0.023), coal)
    mesh.ellipsoid((0, 0.841, 0.205), (0.032, 0.028, 0.084), (0.96, 0.36, 0.05))
    for y, z in ((0.592, 0.194), (0.46, 0.17), (0.35, 0.25)):
        mesh.ellipsoid((0, y, z), (0.023, 0.023, 0.02), coal)
    mesh.write(folder / 'snowman.p3d')


def generate(folder):
    folder.mkdir(parents=True, exist_ok=True)
    closed_wagon(folder)
    flat_wagon(folder)
    snowman(folder)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    generate(parser.parse_args().folder)
