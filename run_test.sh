export LEAN_CB_LIBPQ_INCLUDE_DIR=/opt/homebrew/Cellar/libpq/18.3/include
export LEAN_CB_LIBPQ_LIB_DIR=/opt/homebrew/Cellar/libpq/18.3/lib
export PATH=/opt/homebrew/Cellar/libpq/18.3/bin:$PATH

export PGHOST=localhost
export PGPORT=5432
export PGDATABASE=lean_cb_libpq_test
export PGUSER=app
export PGPASSWORD=a

lake clean
lake exec Test