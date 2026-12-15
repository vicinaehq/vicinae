// Throws on every render: shows the failed card and "Show Widget Error".
export default function ErrorWidget(): never {
  throw new Error("Fixture: intentional render error");
}
