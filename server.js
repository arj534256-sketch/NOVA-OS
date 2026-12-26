
import express from "express";
import { createClient } from "@supabase/supabase-js";

const app = express();
app.use(express.json());

const PORT = process.env.PORT || 3000;

const supabaseUrl = process.env.SUPABASE_URL;
const supabaseKey = process.env.SUPABASE_ANON_KEY;

let supabase = null;

if (supabaseUrl && supabaseKey) {
  supabase = createClient(supabaseUrl, supabaseKey);
}

app.get("/", (req, res) => {
  res.json({
    name: "NOVA OS",
    service: "NOVA API",
    status: "online",
    version: "0.1.0"
  });
});

app.get("/health", (req, res) => {
  res.json({ status: "ok" });
});

app.get("/supabase-status", (req, res) => {
  res.json({
    connected: Boolean(supabase),
    service: "NOVA API"
  });
});

app.listen(PORT, "0.0.0.0", () => {
  console.log(`NOVA API running on port ${PORT}`);
});
