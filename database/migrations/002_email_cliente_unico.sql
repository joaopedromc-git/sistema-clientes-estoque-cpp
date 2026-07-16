CREATE UNIQUE INDEX IF NOT EXISTS uq_clientes_email_lower
ON clientes (LOWER(email))
WHERE email IS NOT NULL;