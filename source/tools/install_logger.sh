#!/bin/bash
set -euo pipefail

# Setup-Skript to be located in PROJECTSOURCE/src/tools (next to mqtt_logger.py).
# It creates/refreshes venv, installs requirements
# and creates a systemd-service an.
# REQUIREMENTS: Existing data output folder: $PROJECT_DIR/data/collect"

# --- Paths ---
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(realpath "$SCRIPT_DIR/../..")"       # -> PROJECTSOURCE
VENV_DIR="$PROJECT_DIR/.venv"
REQUIREMENTS="$PROJECT_DIR/requirements.txt"
PY_SCRIPT="$SCRIPT_DIR/mqtt_logger_v02.py"

SERVICE_FILE="/etc/systemd/system/mqtt_logger.service"
LOG_PATH="$PROJECT_DIR/mqtt_logger.log"
ERR_PATH="$PROJECT_DIR/mqtt_logger.err"

DATA_DIR="$PROJECT_DIR/data/collect"                

echo "[INFO] PROJECTSOURCE:     $PROJECT_DIR"
echo "[INFO] Tools-Dir:         $SCRIPT_DIR"
echo "[INFO] Python-script:     $PY_SCRIPT"
echo "[INFO] Venv:              $VENV_DIR"
echo "[INFO] Service-File:      $SERVICE_FILE"

# --- Pre check ---
if [[ ! -f "$PY_SCRIPT" ]]; then
  echo "[ERROR] $PY_SCRIPT not found. Make sure mqtt_logger.py exists in PROJECTSOURCE/src/tools and restart."
  exit 1
fi

if [[ ! -d "$DATA_DIR" ]]; then
  echo "[WARN] Dir is missing: $DATA_DIR"
  echo "       Please create correct data output folder."
fi

# --- Create venv ---
if [[ ! -d "$VENV_DIR" ]]; then
  echo "[INFO] Creating venv ..."
  python3 -m venv "$VENV_DIR"
fi

echo "[INFO] Activate venv ..."
# shellcheck disable=SC1090
source "$VENV_DIR/bin/activate"

python -m pip install --upgrade pip

# --- Install python requirements ---
if [[ ! -f "$REQUIREMENTS" ]]; then
  echo "[INFO] No requirements.txt found. Create one ..."
  echo "paho-mqtt>=1.6.1" > "$REQUIREMENTS"
fi

echo "[INFO] Install dependancies from $REQUIREMENTS ..."
pip install -r "$REQUIREMENTS"

# === Health-Check: Broker reachable? ===
echo "[INFO] Check MQTT-Broker ($BROKER_IP:$BROKER_PORT) ..."
if nc -z -w 3 "$BROKER_IP" "$BROKER_PORT"; then
  echo "[OK] MQTT-Broker is reachable."
else
  echo "[WARN] MQTT-Broker $BROKER_IP:$BROKER_PORT is NOT reachable."
  echo "       Logger Service is setup anyway."
fi


# --- setup systemd-service ---
RUN_USER="$(whoami)"

echo "[INFO] Write systemd-service to $SERVICE_FILE ..."
sudo tee "$SERVICE_FILE" > /dev/null <<EOF
[Unit]
Description=MQTT Data Logger for BME688
After=network.target

[Service]
Type=simple
User=$RUN_USER
WorkingDirectory=$SCRIPT_DIR
ExecStart=$VENV_DIR/bin/python $PY_SCRIPT
StandardOutput=append:$LOG_PATH
StandardError=append:$ERR_PATH
Restart=always
RestartSec=5

[Install]
WantedBy=multi-user.target
EOF

echo "[INFO] Service activated and started ..."
sudo systemctl daemon-reload
sudo systemctl enable mqtt_logger.service
sudo systemctl restart mqtt_logger.service

echo
echo "[INFO] Done. State:"
sudo systemctl status mqtt_logger.service --no-pager
echo
echo "[HINWEIS] Laufende Logs: tail -f \"$LOG_PATH\""
