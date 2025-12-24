import osmnx as ox
import networkx as nx

SPEED_KMPH = 50  # Constant speed in km/h

def get_distance_km(G, node1, node2):
    route = nx.shortest_path(G, node1, node2, weight="length")
    length = nx.path_weight(G, route, weight="length")
    return length / 1000  # meters to km

def nearest_neighbor_with_spoilage(G, stations, node_ids):
    n = len(stations)
    visited = [False] * n
    order = [0]
    visited[0] = True
    total_time = 0
    eta_list = []
    current = 0

    for _ in range(n-1):
        min_time = float('inf')
        next_station = None
        for i in range(1, n):
            if not visited[i]:
                dist = get_distance_km(G, node_ids[current], node_ids[i])
                travel_time = dist / SPEED_KMPH
                spoilage = stations[i].get('spoilage_time', 999)
                if total_time + travel_time <= spoilage and travel_time < min_time:
                    min_time = travel_time
                    next_station = i
        if next_station is None:
            return None  # No valid route
        total_time += min_time
        visited[next_station] = True
        order.append(next_station)
        eta_list.append({
            "station": stations[next_station]['label'],
            "eta_hours": round(total_time, 2)
        })
        current = next_station

    # Return to start
    dist = get_distance_km(G, node_ids[current], node_ids[0])
    total_time += dist / SPEED_KMPH
    order.append(0)

    return order, eta_list, total_time

def generate_route_with_eta(stations):
    G = ox.graph_from_point((stations[0]['lat'], stations[0]['lng']), dist=10000, network_type='drive')
    node_ids = [ox.distance.nearest_nodes(G, s['lng'], s['lat']) for s in stations]

    result = nearest_neighbor_with_spoilage(G, stations, node_ids)
    if result is None:
        raise ValueError("No valid route found within spoilage constraints.")

    order, eta_list, total_time = result

    # Build GeoJSON route
    route_coords = []
    for i in range(len(order) - 1):
        a, b = node_ids[order[i]], node_ids[order[i + 1]]
        segment = nx.shortest_path(G, a, b, weight="length")
        segment_coords = [(G.nodes[n]['x'], G.nodes[n]['y']) for n in segment]
        if i != 0:
            segment_coords = segment_coords[1:]  # avoid duplicate
        route_coords.extend(segment_coords)

    geojson = {
        "type": "FeatureCollection",
        "features": [{
            "type": "Feature",
            "geometry": {
                "type": "LineString",
                "coordinates": route_coords
            },
            "properties": {
                "type": "route"
            }
        }]
    }

    return {
        "geojson": geojson,
        "etas": eta_list,
        "ordered_stations": [stations[i] for i in order]
    }
