export LEAN_CB_LIBPQ_INCLUDE_DIR=/opt/homebrew/Cellar/libpq/18.3/include
export LEAN_CB_LIBPQ_LIB_DIR=/opt/homebrew/Cellar/libpq/18.3/lib

export DB_HOST=localhost
export DB_PORT=5432
export DB_DBNAME=tunnelbau
export DB_USER=app
export DB_PASSWORD=a

lake clean
lake exec Test