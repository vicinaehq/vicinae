-- Fetched from the page behind a copied link, only when link previews are enabled.
ALTER TABLE selection ADD COLUMN link_title TEXT;
ALTER TABLE selection ADD COLUMN link_description TEXT;
ALTER TABLE selection ADD COLUMN link_image TEXT;
