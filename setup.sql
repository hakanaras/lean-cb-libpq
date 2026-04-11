DROP TABLE IF EXISTS personnel;

CREATE TABLE personnel (
  id BIGINT PRIMARY KEY,
  last_name VARCHAR(255),
  supervisor VARCHAR(255),
  age SMALLINT
);

INSERT INTO personnel (id, last_name, supervisor, age) VALUES
  (1, 'Knuth', NULL, 30),
  (2, 'Ritchie', 'Knuth', 45),
  (3, 'Stroustrup', 'Ritchie', 50),
  (4, 'Gosling', 'Stroustrup', 28),
  (5, 'Kernighan', 'Knuth', 35),
  (6, 'Torvalds', 'Knuth', 29);

DROP TABLE IF EXISTS binaries;

CREATE TABLE binaries (
  id BIGINT PRIMARY KEY,
  label VARCHAR(255) NOT NULL,
  payload BYTEA NOT NULL
);

INSERT INTO binaries (id, label, payload) VALUES
  (1, 'seed', decode('000102ff7f', 'hex'));