// Stripe Checkout for the one-time Pro purchase.
// Secrets are set with:  firebase functions:secrets:set STRIPE_SECRET_KEY
//                        firebase functions:secrets:set STRIPE_WEBHOOK_SECRET
// Non-secret config (set in functions/.env or the environment):
//   STRIPE_PRICE_ID   price_... from the Stripe dashboard (test mode first)
//   SITE_URL          https://pad-mix.web.app

const { onRequest } = require("firebase-functions/v2/https");
const { defineSecret } = require("firebase-functions/params");
const logger = require("firebase-functions/logger");
const admin = require("firebase-admin");
const Stripe = require("stripe");

admin.initializeApp();
const db = admin.firestore();

const STRIPE_SECRET_KEY = defineSecret("STRIPE_SECRET_KEY");
const STRIPE_WEBHOOK_SECRET = defineSecret("STRIPE_WEBHOOK_SECRET");

const SITE_URL = process.env.SITE_URL || "https://pad-mix.web.app";

// POST /createCheckoutSession -> { url }  (redirect the buyer to this URL)
exports.createCheckoutSession = onRequest(
  { secrets: [STRIPE_SECRET_KEY], cors: [SITE_URL], region: "asia-southeast1" },
  async (req, res) => {
    if (req.method !== "POST") {
      res.status(405).json({ error: "method_not_allowed" });
      return;
    }
    const priceId = process.env.STRIPE_PRICE_ID;
    if (!priceId) {
      res.status(500).json({ error: "price_not_configured" });
      return;
    }
    try {
      const stripe = new Stripe(STRIPE_SECRET_KEY.value());
      const session = await stripe.checkout.sessions.create({
        mode: "payment",
        line_items: [{ price: priceId, quantity: 1 }],
        success_url: `${SITE_URL}/?purchase=success&session={CHECKOUT_SESSION_ID}`,
        cancel_url: `${SITE_URL}/?purchase=cancelled`,
        // Lets the app or support look the purchase up later.
        metadata: { product: "mix_practice_pro" },
      });
      res.json({ url: session.url });
    } catch (err) {
      logger.error("createCheckoutSession failed", err);
      res.status(500).json({ error: "checkout_failed" });
    }
  }
);

// Stripe -> this endpoint. Only trusted source of "paid" status.
exports.stripeWebhook = onRequest(
  { secrets: [STRIPE_SECRET_KEY, STRIPE_WEBHOOK_SECRET], region: "asia-southeast1" },
  async (req, res) => {
    const stripe = new Stripe(STRIPE_SECRET_KEY.value());
    let event;
    try {
      event = stripe.webhooks.constructEvent(
        req.rawBody,
        req.headers["stripe-signature"],
        STRIPE_WEBHOOK_SECRET.value()
      );
    } catch (err) {
      logger.warn("Invalid Stripe signature", err.message);
      res.status(400).send("invalid signature");
      return;
    }

    if (event.type === "checkout.session.completed") {
      const s = event.data.object;
      if (s.payment_status === "paid") {
        // Document id = session id, so retries from Stripe are idempotent.
        // Clients cannot read or write this collection (default-deny in firestore.rules).
        await db.collection("stripe_purchases").doc(s.id).set(
          {
            status: "paid",
            product: s.metadata?.product || null,
            amountTotal: s.amount_total,
            currency: s.currency,
            email: s.customer_details?.email || null,
            createdAt: admin.firestore.FieldValue.serverTimestamp(),
          },
          { merge: true }
        );
      }
    }
    res.json({ received: true });
  }
);
