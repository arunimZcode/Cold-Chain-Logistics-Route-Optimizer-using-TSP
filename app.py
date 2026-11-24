from flask import Flask, request, jsonify
from flask_cors import CORS
from map_extractor import generate_route_with_eta

app = Flask(__name__)
CORS(app, resources={r"/*": {"origins": "*"}}, supports_credentials=True)

@app.route('/generate-route', methods=['POST'])
def generate_route():
    data = request.get_json()
    if not data or 'stations' not in data:
        return jsonify({'error': 'No stations provided'}), 400
    try:
        result = generate_route_with_eta(data['stations'])
        return jsonify(result)
    except ValueError as e:
        return jsonify({'error': str(e)}), 400

if __name__ == '__main__':
    app.run(host="0.0.0.0", port=5000)
