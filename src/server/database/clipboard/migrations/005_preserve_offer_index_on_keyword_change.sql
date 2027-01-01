DROP TRIGGER selection_auk;

CREATE TRIGGER selection_auk AFTER UPDATE OF keywords ON selection BEGIN
  DELETE FROM selection_fts WHERE rowid = (
    SELECT max(rowid) FROM selection_fts
    WHERE selection_id = old.id AND content = old.keywords
  );
  INSERT INTO selection_fts (selection_id, content)
    VALUES (new.id, new.keywords);
END;
