CREATE TABLE index_source (
  source TEXT PRIMARY KEY,
  name TEXT NOT NULL,
  icon TEXT,
  sync_gen INTEGER NOT NULL DEFAULT 0,
  updated_at INTEGER NOT NULL
);

CREATE TABLE index_item (
  source TEXT NOT NULL REFERENCES index_source(source) ON DELETE CASCADE,
  id TEXT NOT NULL,
  title TEXT NOT NULL,
  subtitle TEXT NOT NULL DEFAULT '',
  keywords_json TEXT NOT NULL DEFAULT '[]',
  icon TEXT,
  action_type TEXT NOT NULL,
  action_target TEXT NOT NULL,
  action_title TEXT,
  action_app TEXT,
  action_fallback_text TEXT,
  action_concealed INTEGER NOT NULL DEFAULT 0,
  visit_count INTEGER NOT NULL DEFAULT 0,
  last_visited_at INTEGER NOT NULL DEFAULT 0,
  sync_gen INTEGER NOT NULL DEFAULT 0,
  updated_at INTEGER NOT NULL,
  PRIMARY KEY (source, id)
);

CREATE INDEX idx_index_item_source_gen ON index_item(source, sync_gen);
